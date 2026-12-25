# row_import_blocks.py - check (22.12, BF3A80 PhysicalDirectory_GetFileDate): a C++ row that hands a block of its own frame to a Win32 import
# which FILLS a known structure must give a block at least that large from the place it passes. BF3A80 passed  advance(&string2, 28)  of
#   struct { String part; u8 rest[40]; } string2_   (48 bytes)  to GetFileAttributesExA, which writes WIN32_FILE_ATTRIBUTE_DATA (36 bytes) there:
# 16 bytes past the block. On Windows that overwrote other locals unseen; on Linux (native boot) it overwrote saved registers (rbx) and the
# boot stopped. Same class: FindFirstFileA (WIN32_FIND_DATAA 320), GetSystemTime (SYSTEMTIME 16), FileTimeToSystemTime, GetFileTime, ...
# 24.12 memguard: also exe::<Name>(...) calls of EXE_OUT and frame blocks of FRAME classes (below).
# Scan: every  imported(kImport_<name>), <self>, {args}  in src/x64/clean (rows: own/, generated_*, lanes), for the out-parameters in OUT below.
# The argument is resolved inside its function: V / &V / &V.field_<hex> / &V[k] / advance(&V, n) with V declared as  T V{} / T V[n]{}  or as the
# .part of  struct { T part; u8 rest[n]; } W_  (T& V = W_.part). Sizes: base words, sizes of the static_assert(sizeof(T) == n) lines of the
# module headers and shared/, String = 8. A place that cannot be resolved is listed as "open" (not a failure).
#   python -B tools/checks/row_import_blocks.py             FAIL when a block is too small
#   python -B tools/checks/row_import_blocks.py --selftest  also the plant: too small blocks in the rewritten BF3A80 (own/files/disk_folder.cpp) and in three rows must FAIL (CAUGHT)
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
# 24.12 (memguard, ASan on A40): exe functions called from rows  exe::<Name>(self, ...)  that build an object of known size in the place given:
# exe function -> {argument index: bytes}. SceneTokenizer 8D9F20 writes up to +0x837 (8F5670 allocates 2104 for it); GameSettings_Load 8D8190 and
# 8F7D00 gave 0x830 / 0x85C - 0x2C: 8 bytes past the block, the sanitizer named it (stack-buffer-overflow, vfsa_r4_5_arch.h:141).
EXE_OUT = {'SceneTokenizer_ConstructFromStream': {0: 0x838}}
# 24.12: frame blocks  struct { T part; u8 rest[n]; } V_{}  of an exe class whose real size is known must hold it whole, whatever the row then calls:
# a module's T is only the part that module reads (LuaObject 4..12 bytes), the exe's functions write the whole object. The generator gave LuaObject
# blocks 17 bytes at 89 places (12 at one); the sanitizer named globalsOf (lua_values.cpp:169, 20-byte write, FoliageSystem_ParseTypeTable AE84E0).
# Sizes: LuaObject 0x14 (script/game_camera_modifier_parse_lua_types.h, lua_values.cpp writes 20), SceneTokenizer 0x838 (8F5670 allocates 2104).
FRAME = {'LuaObject': 0x14, 'SceneTokenizer': 0x838}
FRAME_BLOCK = re.compile(r'struct\s*\{\s*(\w+)\s+part\s*;\s*u8\s+rest\[(0x[0-9A-Fa-f]+|\d+)\]\s*;\s*\}\s*(\w+)\s*\{\}')
BASE = {'u8': 1, 's8': 1, 'char': 1, 'bool': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'float': 4, 'int': 4, 'unsigned': 4, 'u64': 8, 's64': 8, 'double': 8, 'String': 8}
CALL = re.compile(r'imported\(kImport_(\w+)\)\s*,\s*[^,]+,\s*\{')
# 25.12 (train 5): the rewritten code of own/files and own/menu names the import by its place and calls it without a constant of its own:
#   windows(exe::var::import::kernel32_X, {args})   call<R>(imported(exe::var::import::kernel32_X), 0, {args})   call<R>(global<u32>(...), 0, {args})
# Some places have a word of their own (exe::var::imports::findFirst): ALIAS.
IMPORT = r'(?:game::)?exe::var::imports?::(\w+)'
NAMED_CALL = re.compile(r'(?:\bwindows(?:<\w+>)?\(\s*' + IMPORT + r'\s*,\s*|\b(?:imported|global<u32>)\(\s*' + IMPORT + r'\s*\)\s*,[^,{]+,\s*)\{')
ALIAS = {'findFirst': 'FindFirstFileA', 'findNext': 'FindNextFileA', 'getSystemTimeAsFileTime': 'GetSystemTimeAsFileTime', 'systemTime': 'GetSystemTime',
         'toFileTime': 'SystemTimeToFileTime', 'readFile': 'ReadFile', 'writeFile': 'WriteFile'}
def import_name(m):
    n = m.group(1) or m.group(2)
    return ALIAS.get(n, n.split('_', 1)[1] if '_' in n else n)
EXE_CALL = re.compile(r'\bexe::(' + '|'.join(EXE_OUT) + r')\s*\(')
SIZE = re.compile(r'(?:static_assert\(|&&\s*)sizeof\((\w+)\)\s*==\s*(0x[0-9A-Fa-f]+|\d+)(?=\s*(?:\)|&&|,))')

def sizes_of(folder):
    """static_assert sizes of the headers of one module folder and of own/shared"""
    s = dict(BASE)
    for d in (folder, os.path.join(C, 'own', 'shared')):
        for f in os.listdir(d) if os.path.isdir(d) else []:
            if f.endswith('.h'):
                for n, v in SIZE.findall(open(os.path.join(d, f), encoding='utf-8', errors='replace').read()): s.setdefault(n, int(v, 0))
    return s

def args_of(text, at):
    """the top-level arguments of the {...} or (...) that starts at text[at]"""
    depth, cur, out, i = 0, '', [], at
    while i < len(text):
        ch = text[i]
        if ch in '({[': depth += 1
        if ch in ')}]': depth -= 1
        if depth == 0: out.append(cur.strip()); return [a for a in out if a]
        if ch == ',' and depth == 1: out.append(cur.strip()); cur = ''
        elif not (depth == 1 and ch in '{(' and i == at): cur += ch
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
            if override and rel not in override: continue                 # a plant: only the file it is in (24.12: five scans of the whole tree took 12 minutes)
            text = override.get(rel) if override and rel in override else open(p, encoding='utf-8', errors='replace').read()
            for m in FRAME_BLOCK.finditer(text):
                T, rest = m.group(1), int(m.group(2), 0)
                if T not in FRAME: continue
                if sizes is None: sizes = sizes_of(root)
                own = os.path.join(root, re.sub(r'(?:_\d+)?\.cpp$', '_types.h', f))
                ts = dict(sizes); ts.update((n, int(v, 0)) for n, v in SIZE.findall(open(own, encoding='utf-8', errors='replace').read())) if os.path.isfile(own) else None
                where = '%s:%d frame block %s of %s' % (rel, text.count('\n', 0, m.start()) + 1, m.group(3), T)
                if T not in ts: open_.append(where); continue
                # 24.12 (ASan sweep, IJN11 SceneClass_ReadStockLists): a second object of the class at advance(&V, k) of the same block, up to the
                # end of the function: the block must hold it too (k + the class)
                v = re.search(r'(\w+)&\s+(\w+)\s*=\s*' + m.group(3) + r'\.part\s*;', text[m.end():m.end() + 300])
                end = text.find('\n}', m.end()); end = len(text) if end < 0 else end
                # only where an object of the class is: destructed there (LuaObject_Destruct) or filled there (LuaStateOwner_GetGlobals' out)
                adv = r'advance\(\s*&' + (v.group(2) if v else '') + r'\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\)'
                ks = [int(k, 0) for k in re.findall(r'(?:LuaObject_Destruct\(\s*|LuaStateOwner_GetGlobals\([^,()]*(?:\([^()]*\))?[^,()]*,\s*)' + adv, text[m.end():end])] if v and T == 'LuaObject' else []
                need = max([FRAME[T]] + [k + FRAME[T] for k in ks])
                if ts[T] + rest < need: bad.append('%s: %d + rest[%d] = %d bytes, %s at +%d needs %d (%d short)' % (where, ts[T], rest, ts[T] + rest, T, max(ks), need, need - ts[T] - rest)) if ks and need > FRAME[T] and ts[T] + rest >= FRAME[T] else None
                if ts[T] + rest < FRAME[T]: bad.append('%s: %d + rest[%d] = %d bytes, the exe\'s %s is %d (%d short)' % (where, ts[T], rest, ts[T] + rest, T, FRAME[T], FRAME[T] - ts[T] - rest))
                else: ok += 1
            calls = [(m, m.group(1), OUT.get(m.group(1))) for m in CALL.finditer(text)] + [(m, m.group(1), EXE_OUT.get(m.group(1))) for m in EXE_CALL.finditer(text)]
            calls += [(m, import_name(m), OUT.get(import_name(m))) for m in NAMED_CALL.finditer(text)]
            for m, called, need in calls:
                if not need: continue
                if sizes is None: sizes = sizes_of(root)
                own = os.path.join(root, re.sub(r'(?:_\d+)?\.cpp$', '_types.h', f))   # names repeat across a folder's headers (Object_10 ...): the file's own types first
                fs = dict(sizes); fs.update((n, int(v, 0)) for n, v in SIZE.findall(open(own, encoding='utf-8', errors='replace').read())) if f != os.path.basename(own) and os.path.isfile(own) else None
                fs.update((n, int(v, 0)) for n, v in SIZE.findall(text))                     # rewritten code keeps the structures of Windows in the file itself
                args = args_of(text, m.end() - 1)
                start = max(text.rfind('\n}', 0, m.start()), 0); body = text[start:m.start()]   # the function so far
                line = text.count('\n', 0, m.start()) + 1
                for k, n in need.items():
                    if k >= len(args): continue
                    pl = place(args[k])
                    if not pl: continue
                    var, off = pl
                    size, elem = block(body, var, fs or sizes)
                    if isinstance(off, tuple): off = off[1] * (elem or 0) if elem else None
                    where = '%s:%d %s arg %d %s' % (rel, line, called, k, args[k])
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
        rel = 'src/x64/clean/own/files/disk_folder.cpp'                   # BF3A80 (dateOf) since train 5
        t = open(os.path.join(R, rel), encoding='utf-8').read()
        for what, old, new, name in (
                ('BF3A80 attributes of 20 bytes', 'sizeof(FileAttributes) == 0x24', 'sizeof(FileAttributes) == 0x14', 'GetFileAttributesExA'),
                ('BF3A80 a time of 8 bytes', 'sizeof(SystemTime) == 0x10', 'sizeof(SystemTime) == 0x8', 'FileTimeToSystemTime'),
                ('BF4000 names of 260 bytes in all', 'sizeof(FoundFile) == 0x140', 'sizeof(FoundFile) == 0x104', 'FindFirstFileA')):
            planted = t.replace(old, new); pbad, _, _ = scan({rel: planted})
            caught = planted != t and any('disk_folder.cpp' in b and name in b for b in pbad)
            print('row_import_blocks plant (%s):' % what, 'CAUGHT' if caught else 'MISSED'); r = r or (0 if caught else 1)
        rel = 'src/x64/clean/own/generated_mixed/xshared8f7d00e_01.cpp'
        t = open(os.path.join(R, rel), encoding='utf-8').read(); planted = t.replace('u8 rest[44]; } sceneTokenizer_', 'u8 rest[36]; } sceneTokenizer_')
        pbad, _, _ = scan({rel: planted})
        caught = planted != t and any('xshared8f7d00e_01.cpp' in b and 'SceneTokenizer_ConstructFromStream' in b for b in pbad)
        print('row_import_blocks plant (8F7D00 tokenizer rest[36]):', 'CAUGHT' if caught else 'MISSED'); r = r or (0 if caught else 1)
        rel = 'src/x64/clean/own/generated_scene/xsceneae84e0f_01.cpp'
        t = open(os.path.join(R, rel), encoding='utf-8').read(); planted = t.replace('struct { LuaObject part; u8 rest[12]; } luaObject2_{}', 'struct { LuaObject part; u8 rest[9]; } luaObject2_{}')
        pbad, _, _ = scan({rel: planted})
        caught = planted != t and any('xsceneae84e0f_01.cpp' in b and 'luaObject2_ of LuaObject' in b for b in pbad)
        print('row_import_blocks plant (AE84E0 LuaObject rest[9]):', 'CAUGHT' if caught else 'MISSED'); r = r or (0 if caught else 1)
        rel = 'src/x64/clean/own/generated_scene/xscene4e7ef0e_01.cpp'
        t = open(os.path.join(R, rel), encoding='utf-8').read(); planted = t.replace('u8 rest[36]; } luaObject2_{}', 'u8 rest[33]; } luaObject2_{}')
        pbad, _, _ = scan({rel: planted})
        caught = planted != t and any('xscene4e7ef0e_01.cpp' in b and 'luaObject2_' in b and 'at +20' in b for b in pbad)
        print('row_import_blocks plant (4E7EF0 LuaObject at +20, rest[33]):', 'CAUGHT' if caught else 'MISSED'); r = r or (0 if caught else 1)
    print('row_import_blocks:', 'FAIL' if r else 'ok'); return r

if __name__ == '__main__': sys.exit(main())
