# name_generated.py - the machine-made C++ of src/x64/clean/own (generated_*, lanec_*) calls the game's functions and reads its variables by NAME, not by address.
#   python -B tools/build/name_generated.py census [FOLDER...]    classify every 5..8-digit hex number: (a) row key, (b) code address, (c) data address,
#                                                                 (d) field offset, (e) value; per folder (default: every generated_* and lanec_* folder, and shared)
#   python -B tools/build/name_generated.py apply FOLDER...       rewrite (b) and (c) to game::exe::fn:: / game::exe::var:: names; addresses without a name get an auto row in
#                                                                 src/game/exe/exe.tsv (state '?'); then run exe_names.py to write own/exe/addresses.h
#   python -B tools/build/name_generated.py text FILE...          the same rewrite on files outside own (a generator's fresh output), names already in exe.tsv first
#   python -B tools/build/name_generated.py values FOLDER...      class e with a clear meaning: floatBits(0.01f), maxItems(12) (vector max_size), u32(-28)
#   python -B tools/build/name_generated.py vendor               the same naming in the files of vendor/bsp_src/src the player build compiles (asm blocks and subst rule texts kept)
#        [--keep-int src/game/exe/vendor_keep_int.txt]          files where a name stays int(...) (x32::GuestFn<int> templates and the like; found by the proof)
#   python -B tools/build/name_generated.py dedupe                after a merge: auto rows whose address got a hand name in exe.tsv go, the code uses the hand name
#   python -B tools/build/name_generated.py list FOLDER CLASS     the lines of one class (a b b+ b- c c+ d e)
# Rules of the rewrite (it must not change one instruction; tools/build/name_generated_proof.py compares dumpbin /disasm of every module before and after):
#   - only numbers that are a function start of the game (b), an address inside one of the file's own functions (b+: return places, written as fn + offset),
#     or a place in .rdata/.data (c) are rewritten; the number's type is kept: 0x41DD40u -> name, 0x41DD40 (int) -> int(name)
#   - the row keys {0x44C270, "auto_menu", "Name", GAME_MEMBER(F)} become {EXE_ROW(fn::menu::Name), ...}: one name, its address once in exe.tsv
#     (k3gen/k3scan/k3audit, abi_check, port.py moved() and the tests read both forms through src/x64/clean/exe_rows.py)
#   - names: exe.tsv first, then tools/lifter/names (bsp_names.tsv, names_by_subsystem.tsv), then generated.tsv / lanec.tsv; no name = fn_<ADDR>, a text in .rdata
#     = text_<words>, other data = data_<ADDR>. Each auto row is "fn|var ADDRESS subsystem::name - ? auto: <where the name came from>".
import collections, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
OWN = ROOT + '/src/x64/clean/own'; TSV = ROOT + '/src/game/exe/exe.tsv'; NAMES = ROOT + '/tools/lifter/names'
EXE = os.environ.get('BSP_GAME_EXE', ROOT + '/assets/ref/bsp_hybrid.exe')
if not os.path.exists(EXE): EXE = 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe'
# bsp_hybrid.exe (MD5 70602C3A..): image base 0x400000
TEXT, RDATA, DATA, RSRC, ULTRA, END = 0x401000, 0xCE2000, 0xE08000, 0x10A0000, 0x122F000, 0x1261000
TEXT_END = 0xCE1136
PREFIX = 'game::exe::'
# how a kept int, a float's bits, a vector max_size and a negative word are written (own: the helpers of own/auto/auto_support.h; vendor: plain C++)
DIALECT = {'int': 's32(%s)', 'kept': 's32(%s)', 'float': 'floatBits(%s)', 'max': 'maxItems(%d)', 'neg': 'u32(-%d)'}

HEX = re.compile(r'(?<![\w.])0[xX]([0-9A-Fa-f]+)([uU]?(?:ll|LL|l|L)?[uU]?)(?![\w.])')
ROW = re.compile(r'^\s*\{\s*0x[0-9A-Fa-f]+u?\s*,\s*"|GAME_(?:MEMBER|METHOD|REGISTERS|STDCALL|CDECL)\s*\(|^\s*(?:X\d+_)?_?(?:MEMBER|CDECL|REGISTERS|STDCALL|DELETE_WITH|AIH|AIP|ANP|GUI_ROW|TYPE_NUMBER|TYPE_TEST|ROW|CLASS|THING|VALUE|ENTER|LEAVE|MENU_ROW|MENU_ROW2|S_)\s*\(|\{\s*0x[0-9A-Fa-f]+u?\s*,\s*&k3a_')

def folders(args):
    if args: return [a.rstrip('/') for a in args]
    return sorted(d for d in os.listdir(OWN) if d.startswith(('generated_', 'lanec_')) and os.path.isdir(OWN + '/' + d)) + ['shared']

# ---- the game's image
_img = None
def image():
    global _img
    if _img is None:
        b = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', b, 0x3C)[0]; n = struct.unpack_from('<H', b, pe + 6)[0]; opt = pe + 24
        so = opt + struct.unpack_from('<H', b, pe + 20)[0]; secs = [struct.unpack_from('<8sIIII', b, so + 40 * i) for i in range(n)]
        _img = (b, [(0x400000 + va, vs, rs, ro) for _, vs, va, rs, ro in secs])
    return _img
def read(va, n):
    b, secs = image()
    for start, vs, rs, ro in secs:
        if start <= va < start + rs: return b[ro + va - start: ro + va - start + n]
    return b''
def text_at(va):
    """the NUL-terminated ASCII text at va in .rdata/.data, or None"""
    s = read(va, 120); end = s.find(b'\0')
    if end < 2: return None
    s = s[:end]
    if all(32 <= c < 127 for c in s) and sum(chr(c).isalpha() for c in s) >= 2: return s.decode()
    return None

# ---- what is known about addresses
class Known:
    def __init__(s):
        s.exe = {}; s.exe_name = {}                            # (kind, addr) -> name; exe.tsv
        s.rows = []
        for line in open(TSV, encoding='utf-8'):
            if not line.strip() or line.startswith('#'): s.rows.append(line); continue
            f = line.rstrip('\n').split('\t'); s.rows.append(line)
            a = int(f[1], 16); s.exe.setdefault((f[0], a), f[2]); s.exe_name[(f[0], f[2])] = a; ROWNAMES[f[0] + '::' + f[2]] = a
        s.db = {}; s.sub = {}
        for line in open(NAMES + '/bsp_names.tsv', encoding='utf-8', errors='replace'):
            f = line.rstrip('\n').split('\t')
            if len(f) >= 2 and re.fullmatch(r'[0-9a-fA-F]{6,8}', f[0]): s.db[int(f[0], 16)] = f[1]
        for line in open(NAMES + '/names_by_subsystem.tsv', encoding='utf-8', errors='replace'):
            f = line.rstrip('\n').split('\t')
            if len(f) >= 3 and re.fullmatch(r'[0-9a-fA-F]{6,8}', f[0]): s.sub[int(f[0], 16)] = f[1]; s.db.setdefault(int(f[0], 16), f[2])
        s.gen = {}                                             # generated.tsv / lanec.tsv: addr -> (subsystem, name)
        for t in ('generated.tsv', 'lanec.tsv'):
            for line in open(OWN + '/' + t, encoding='utf-8', errors='replace'):
                f = line.rstrip('\n').split('\t')
                if len(f) >= 9 and re.fullmatch(r'[0-9A-Fa-f]{6,8}', f[0]): s.gen.setdefault(int(f[0], 16), (f[3], f[8]))
        s.starts = sorted(set(s.db) | set(s.gen) | {a for k, a in s.exe if k == 'fn'})
        s.startset = set(s.starts)
    def owner(s, a):
        """the function start at or below a"""
        import bisect
        i = bisect.bisect_right(s.starts, a) - 1
        return s.starts[i] if i >= 0 else None

def strip(text):
    """the text with comments and string/char literals blanked (same length, same lines)"""
    out = []; i = 0; n = len(text)
    pat = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
    for m in pat.finditer(text):
        out.append(text[i:m.start()]); out.append(re.sub(r'[^\n]', ' ', m[0])); i = m.end()
    out.append(text[i:]); return ''.join(out)

ROWNAMES = {}                                                               # 'fn::x::y' -> address, filled by Known (row keys EXE_ROW(fn::x::y))
def own_rows(text):
    """the addresses this file registers (its own functions)"""
    return {int(m[1], 16) for m in re.finditer(r'\{\s*0x([0-9A-Fa-f]+)u?\s*,\s*"', text)} | \
           {ROWNAMES[m[1]] for m in re.finditer(r'\{\s*EXE_ROW\(\s*([\w:]+)\s*\)\s*,\s*"', text) if m[1] in ROWNAMES} | \
           {int(m[1], 16) for m in re.finditer(r'(?:REGISTERS|MEMBER|CDECL|STDCALL)\s*\(\s*0x([0-9A-Fa-f]+)', text)}

def classify(K, path, text=None):
    """[(start, end, cls, value, suffix)] for every hex number of the file; cls: a b b+ b- c c+ d e (b- = inside another function, c+ = .ultra)"""
    text = text if text is not None else open(path, encoding='utf-8', errors='replace').read()
    clean = strip(text); mine = own_rows(text)
    # the functions of this file: own rows + the module's row file (a _calls.h / _types.h belongs to the _01.cpp next to it)
    out = []
    lines = clean.split('\n'); starts = [0]
    for l in lines: starts.append(starts[-1] + len(l) + 1)
    import bisect
    for m in HEX.finditer(clean):
        v = int(m[1], 16); digits = len(m[1])
        li = bisect.bisect_right(starts, m.start()) - 1; line = lines[li]
        if TEXT <= v < END:
            if ROW.search(line) and _first_in_row(line, m.start() - starts[li]):
                c = 'a'
            elif v < TEXT_END:
                o = K.owner(v)
                if v in K.startset: c = 'b'
                elif o in mine: c = 'b+'
                else: c = 'b-'
            elif v < RSRC: c = 'c'
            elif v < ULTRA: c = 'c'
            else: c = 'c+'
        else:
            if digits < 5: c = 'short'
            elif v < 0x100000 and re.search(r'[+\-]\s*$', clean[max(0, m.start() - 4):m.start()]): c = 'd'
            else: c = 'e'
        out.append((m.start(), m.end(), c, v, m[2], digits))
    return out
def _first_in_row(line, col):
    """the number is the first thing of a row {0x.., or MACRO(0x.."""
    before = line[:col]
    return bool(re.search(r'(?:^|[{,]|\b\w+\s*\()\s*$', before)) and bool(re.search(r'(\{|\b(?:REGISTERS|MEMBER|CDECL|STDCALL|DELETE_WITH|AIH|AIP|ANP|GUI_ROW|TYPE_NUMBER|TYPE_TEST|ROW|CLASS|THING|VALUE|ENTER|LEAVE|MENU_ROW|MENU_ROW2|S_)\s*\()\s*$', before))

def files(folder):
    d = OWN + '/' + folder
    for dp, _, fs in os.walk(d):
        for f in sorted(fs):
            if f.endswith(('.cpp', '.h', '.inc', '.hpp')): yield (dp + '/' + f).replace('\\', '/')

def final(cl, rep, why):
    """the class of the report: a row key, b function, b+ return place, c data, d layout (array size, static_assert, negative offset), e value, x left in range"""
    if cl == 'a': return 'a'
    if rep is not None: return 'b+' if '+ 0x' in rep and cl.startswith('b') else 'b' if cl.startswith('b') else 'c'
    if cl in ('d', 'e'): return cl
    if why in ('array size', 'preprocessor/assert'): return 'd'
    if why in ('arithmetic', 'mask', 'suffix'): return 'e'
    return 'x'
def census(args, root=None):
    """dry run of apply: what each 5..8-digit hex number would become; nothing is written"""
    global OWN
    if root: OWN = root.rstrip('/') + '/src/x64/clean/own'
    K = Known(); N = Namer(K); extra = call_targets(K); total = collections.Counter(); C = ('a', 'b', 'b+', 'c', 'd', 'e', 'x')
    print('%-28s' % 'folder' + ''.join('%8s' % c for c in C) + '%9s' % 'sum')
    for fo in folders(args):
        c = collections.Counter()
        for p in files(fo):
            t = open(p, encoding='utf-8', errors='replace').read()
            for s0, e0, rep, cl, why in plan(K, N, p, t, extra):
                if cl != 'short': c[final(cl, rep, why)] += 1
        total.update(c); print('%-28s' % fo + ''.join('%8d' % c[k] for k in C) + '%9d' % sum(c.values()))
    print('%-28s' % 'TOTAL' + ''.join('%8d' % total[k] for k in C) + '%9d' % sum(total.values()))
    print('new names it would add: %d' % len(N.new))

def listing(folder, cls):
    K = Known()
    for p in files(folder):
        text = open(p, encoding='utf-8', errors='replace').read(); lines = text.split('\n')
        for s, e, cl, v, suf, dg in classify(K, p, text):
            if cl == cls and dg >= 5: print('%s:%d: %s' % (p[len(OWN) + 1:], text.count('\n', 0, s) + 1, lines[text.count('\n', 0, s)].strip()[:160]))


# ---- names
KEYWORDS = set('alignas alignof and asm auto bitand bitor bool break case catch char class compl concept const consteval constexpr constinit const_cast continue '
               'decltype default delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable namespace new '
               'noexcept not nullptr operator or private protected public register reinterpret_cast requires return short signed sizeof static static_assert '
               'static_cast struct switch template this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while '
               'xor small near far interface IN OUT OPTIONAL CONST VOID BOOL TRUE FALSE NULL min max ERROR DELETE PASCAL CALLBACK WINAPI APIENTRY TEXT RGB hyper pascal cdecl errno stdin stdout stderr assert offsetof'.split())
def ident(text, limit=48):
    """a C++ name from free text: letters, digits, _; no leading _ (reserved names), not a keyword or a Windows macro"""
    t = re.sub(r'[^0-9A-Za-z_]+', '_', text).strip('_'); t = re.sub(r'_+', '_', t)[:limit].rstrip('_')
    if not t: return ''
    if t[0].isdigit(): t = 'n' + t
    if t in KEYWORDS: t += '_'
    return t
MEANINGLESS = re.compile(r'^(?:function|sub|fn|FUN|nullsub|Unwind|unknown|thunk|j)_?[0-9A-Fa-f]*$|^Unwind@', re.I)
SUBS = {'hud_gui': 'hud', 'input_camera': 'camera', 'lua_script': 'script', 'ship_sub': 'ships', 'vfs_asset': 'files', 'water_terrain': 'ocean',
        'model_anim': 'models', 'app_core': 'app', 'flight': 'planes', 'weapon': 'weapons', 'audio': 'sound', 'net': 'network'}

def imports():
    """IAT slot -> 'dll_function' from the import directory of the game's exe"""
    b, secs = image(); pe = struct.unpack_from('<I', b, 0x3C)[0]; opt = pe + 24
    rva, size = struct.unpack_from('<II', b, opt + 96 + 8); out = {}
    def off(va):
        for start, vs, rs, ro in secs:
            if start <= va < start + rs: return ro + va - start
    d = off(0x400000 + rva)
    while d:
        olt, _, _, name, iat = struct.unpack_from('<IIIII', b, d)
        if not name: break
        dll = b[off(0x400000 + name):].split(b'\0')[0].decode().rsplit('.', 1)[0].lower()
        k = 0; table = olt or iat
        while True:
            e = struct.unpack_from('<I', b, off(0x400000 + table) + 4 * k)[0]
            if not e: break
            fn = ('ordinal_%d' % (e & 0xFFFF)) if e & 0x80000000 else b[off(0x400000 + e) + 2:].split(b'\0')[0].decode()
            out[0x400000 + iat + 4 * k] = ident(dll + '_' + fn, 64); k += 1
        d += 20
    return out
def segment(v): return 'rdata' if v < DATA else 'data' if v < RSRC else 'rsrc' if v < ULTRA else 'ultra'
AUTO_NAME = re.compile(r'(?:fn|data|rdata|rsrc|ultra)_[0-9A-F]+$')
def rename(swap_rows, folders_extra=()):
    """swap_rows {(kind, address): new name}: auto rows with a meaningless name take the new name; the machine folders follow"""
    lines = open(TSV, encoding='utf-8').read().split('\n'); i = next(k for k, l in enumerate(lines) if l.startswith('# auto names'))
    taken = {(l.split('\t')[0], l.split('\t')[2]) for l in lines if l.count('\t') >= 2 and not l.startswith('#')}
    swap = {}
    for k in range(i + 1, len(lines)):
        f = lines[k].split('\t')
        if len(f) < 6 or (f[0], int(f[1], 16)) not in swap_rows or not AUTO_NAME.search(f[2]): continue
        new = f[2].rsplit('::', 1)[0] + '::' + swap_rows[(f[0], int(f[1], 16))]
        if (f[0], new) in taken: continue
        taken.add((f[0], new)); swap['game::exe::' + f[0] + '::' + f[2]] = 'game::exe::' + f[0] + '::' + new   # own: game::exe::, vendor: ::game::exe::
        swap['EXE_ROW(' + f[0] + '::' + f[2]] = 'EXE_ROW(' + f[0] + '::' + new   # row keys: EXE_ROW(fn::other::fn_647B60)
        f[2] = new; f[5] = '? auto: constant of vendor/bsp_src'; lines[k] = '\t'.join(f)
    if not swap: return 0
    pat = re.compile('(?:' + '|'.join(re.escape(x) for x in sorted(swap, key=len, reverse=True)) + r')(?!\w|::)'); n = 0   # case X: ends a name too
    paths = [p for d in sorted(os.listdir(OWN)) if d.startswith(('generated_', 'lanec_')) for p in files(d)] + list(folders_extra)
    for p in paths:
        t = open(p, encoding='latin1', newline='').read(); u = pat.sub(lambda m: swap[m[0]], t)
        if u != t: open(p, 'w', encoding='latin1', newline='').write(u); n += 1
    open(TSV, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
    print('name_generated: %d auto rows took the name of a vendor constant, %d files rewritten' % (len(swap), n))
    return len(swap)
class Namer:
    """address -> (kind, name) from exe.tsv; new auto rows for the rest (written by save())"""
    def __init__(s, K):
        s.K = K; s.new = []; s.taken = set(K.exe_name); s.imp = None; s.hint = {}   # hint: address -> the name a hand-written constant gives it (vendor)
    def known(s, v, kinds):
        for k in kinds:
            if (k, v) in s.K.exe: return k, s.K.exe[(k, v)]
        return None
    def unique(s, kind, name, v):
        if (kind, name) not in s.taken: return name
        name2 = '%s_%X' % (name, v)
        return name2 if (kind, name2) not in s.taken else '%s_%X_%d' % (name, v, len(s.new))
    def add(s, kind, v, name, note):
        name = s.unique(kind, name, v); s.taken.add((kind, name)); s.K.exe[(kind, v)] = name; s.K.exe_name[(kind, name)] = v
        s.new.append((kind, v, name, note)); return kind, name
    def function(s, v):
        r = s.known(v, ('fn',))
        if r: return r
        K = s.K; sub = K.sub.get(v) or (K.gen.get(v) or ('other', ''))[0] or 'other'; sub = ident(SUBS.get(sub, sub)) or 'other'
        base = K.db.get(v) or (K.gen.get(v) or ('', ''))[1]; src = 'bsp_names' if v in K.db else 'generated.tsv' if v in K.gen else 'no name'
        name = ident(base) if base and not MEANINGLESS.search(base) else ''
        if not name and v in s.hint: name, src = s.hint[v], 'constant of vendor/bsp_src'
        if name.lower().endswith('_%x' % v) or name.lower().endswith('_%08x' % v): pass
        return s.add('fn', v, sub + '::' + (name or 'fn_%X' % v), '? auto: ' + src)
    def row(s, v, rowname, module):
        """the function a row registers: its exe.tsv name, else <subsystem of the module>::<the row's name>"""
        r = s.known(v, ('fn',))
        if r: return r
        sub = module.split('_', 1)[1] if module.startswith(('auto_', 'lanec_')) else module
        return s.add('fn', v, (ident(SUBS.get(sub, sub)) or 'other') + '::' + (ident(rowname) or 'fn_%X' % v), '? auto: row name')
    def handler(s, v, owner):
        """an exception handler thunk of a frame (mov eax, FuncInfo; jmp __CxxFrameHandler3): eh::<the function whose frame it serves>"""
        r = s.known(v, ('fn',))
        if r: return r
        base = s.function(owner)[1].split('::')[-1] if owner else 'handler_%X' % v
        return s.add('fn', v, 'eh::' + base, '? auto: exception handler of %s' % ('%X' % owner if owner else 'a frame'))
    def data(s, v):
        r = s.known(v, ('var', 'vtable'))
        if r: return r
        if s.imp is None: s.imp = imports()
        if v in s.imp: return s.add('var', v, 'import::' + s.imp[v], '? auto: import table')
        if v in s.hint: return s.add('var', v, segment(v) + '::' + s.hint[v], '? auto: constant of vendor/bsp_src')
        t = text_at(v) if v < RSRC else None
        if t is not None:
            return s.add('var', v, 'text::' + (ident(t, 40) or 'x_%X' % v), '? auto: text "%s"' % re.sub(r'[\t\n"\\]', ' ', t[:40]))
        seg = segment(v)
        return s.add('var', v, '%s::%s_%X' % (seg, seg, v), '? auto: no name')
    def save(s):
        if not s.new: return 0
        text = open(TSV, encoding='utf-8').read()
        mark = '# auto names (tools/build/name_generated.py): addresses that the machine-made C++ uses; "? auto" = the name is a guess (names DB, text, import)\n'
        if mark not in text: text = text.rstrip('\n') + '\n' + mark
        text += ''.join('%s\t0x%X\t%s\t-\t-\t%s\n' % (k, v, n, note) for k, v, n, note in sorted(s.new, key=lambda r: (r[0], r[1])))
        open(TSV, 'w', encoding='utf-8', newline='\n').write(text); n = len(s.new); s.new = []; return n

# ---- the rewrite
LIBROW = re.compile(r'[ \t]*(?:MEMBER|REGISTERS|STDCALL|CDECL)\(\s*(0x[0-9A-Fa-f]+u?)\s*,\s*"(\w+)"')
ROWKEY = re.compile(r'[ \t]*\{\s*(0x[0-9A-Fa-f]+u?)\s*,\s*"(\w+)"\s*,\s*"(\w+)"\s*,\s*GAME_(?:MEMBER|METHOD|REGISTERS|STDCALL|CDECL)\s*\(')
CALLS_FN0 = {'call', 'callWith', 'callRegisters', 'callFloat', 'callFloatRegisters', 'callWithFloat', 'callPlaced', 'callPlacedFloat'}
CALLS_FN1 = {'callVia', 'callRegistersVia', 'callFloatVia', 'callFloatRegistersVia', 'callWithVia', 'callPlacedVia'}
BITOP = re.compile(r'(?:[&|^~*/%]|<<|>>)=?\s*$')
BITOP_AFTER = re.compile(r'\s*(?:[&|^*/%](?![&|])|<<|>>)')
def context(clean, at):
    """(callee, index of the argument) of the innermost open '(' before at, on the same statement; (None, -1) when none"""
    depth = 0; commas = 0; i = at - 1; lo = max(0, at - 600)
    while i >= lo:
        ch = clean[i]
        if ch in ';{}': return None, -1
        if ch == ')': depth += 1
        elif ch == '(':
            if depth == 0:
                m = re.search(r'([A-Za-z_]\w*)\s*(?:<[^;()]*>)?\s*$', clean[max(0, i - 120):i])
                return (m[1] if m else ''), commas
            depth -= 1
        elif ch == ',' and depth == 0: commas += 1
        i -= 1
    return None, -1
def mask_shaped(v):
    if v & (v - 1) == 0: return True                                  # one bit
    t = v >> ((v & -v).bit_length() - 1)
    return t & (t + 1) == 0                                          # one run of ones (0xFFFFFF, 0xC00000, 0xFFFF00)

VENDOR_ROWS = ()                                                         # vendor(): the table macros whose key is named in place
def plan(K, N, path, text, extra_starts=()):
    """[(start, end, replacement or None, cls, why)] for the 5..8-digit hex numbers of one file"""
    clean = strip(text); mine = own_rows(text); out = []
    for s0, e0, cl, v, suf, dg in classify(K, path, text):
        if cl == 'a' and VENDOR_ROWS and v in K.startset:                   # vendor tables AIP(0xA28A60, ...), AIH, S_, ROW: the macro uses the key as a value
            mm = re.search(r'\b(\w+)\s*\(\s*$', clean[clean.rfind('\n', 0, s0) + 1:s0])
            if mm and mm[1] in VENDOR_ROWS:
                kind, name = N.function(v); out.append((s0, e0, PREFIX + 'fn::' + name, cl, 'named')); continue
        if cl == 'a':                                                    # a row key {0xA, "module", "Name", GAME_X(F)}: EXE_ROW(fn::name of A)
            m = ROWKEY.match(text, text.rfind('\n', 0, s0) + 1)
            if m and m.start(1) == s0:
                kind, name = N.row(v, m[3], m[2]); out.append((s0, e0, 'EXE_ROW(fn::%s)' % name, cl, 'named')); continue
            m = LIBROW.match(text, text.rfind('\n', 0, s0) + 1)        # a row of the library tables (own/shared/library_*.inc): MEMBER(0xA, "name", F)
            if m and m.start(1) == s0 and path.endswith('.inc'):
                kind, name = N.function(v) if v in K.db else N.row(v, m[2], 'shared_library')
                out.append((s0, e0, 'EXE_ROW(fn::%s)' % name, cl, 'named')); continue
        if dg < 5 or cl in ('a', 'short', 'd', 'e'): out.append((s0, e0, None, cl, 'class')); continue
        ls = clean.rfind('\n', 0, s0) + 1; le = clean.find('\n', e0); le = len(clean) if le < 0 else le; line = clean[ls:le]; before = clean[ls:s0]
        if line.lstrip().startswith('#') or 'static_assert' in line: out.append((s0, e0, None, cl, 'preprocessor/assert')); continue
        if re.search(r'-\s*$', before) or BITOP.search(before) or BITOP_AFTER.match(clean, e0): out.append((s0, e0, None, cl, 'arithmetic')); continue
        if before.count('[') > before.count(']'): out.append((s0, e0, None, cl, 'array size')); continue
        if mask_shaped(v): out.append((s0, e0, None, cl, 'mask')); continue
        if suf not in ('', 'u', 'U'): out.append((s0, e0, None, cl, 'suffix')); continue
        callee, arg = context(clean, s0)
        if cl in ('b', 'b+', 'b-'):
            start = v in K.startset or v in extra_starts or (callee in CALLS_FN0 and arg == 0) or (callee in CALLS_FN1 and arg == 1) or \
                    (callee in ('enter', 'leaveTo') and arg == 2)
            if start: kind, name = N.function(v); rep = PREFIX + 'fn::' + name
            elif cl == 'b+' or (callee == 'enter' and arg == 3) or (callee == 'trap' and arg == 1):
                o = K.owner(v)
                if o is None or v - o > 0x40000: out.append((s0, e0, None, cl, 'no owner')); continue
                kind, name = N.function(o); rep = '%sfn::%s + 0x%X' % (PREFIX, name, v - o)
                if re.search(r'[*/%]\s*$|\b(?:sizeof|return)\s*$', before) or re.match(r'\s*[*/%.\[]', clean[e0:e0 + 3]): rep = '(' + rep + ')'
            elif (callee == 'push' and arg == 1) or (re.search(r'(?<![=!<>])=\s*$', before) and re.match(r'\s*;', clean[e0:e0 + 4])):
                b = read(v, 10)                                          # a code address kept in a word: an exception handler of the frame, or a function
                if len(b) == 10 and b[0] == 0xB8 and b[5] == 0xE9:        # mov eax, FuncInfo; jmp __CxxFrameHandler3
                    m = None
                    for m in re.finditer(r'^// ([0-9A-F]{6,8})$', text[:s0], re.M): pass
                    kind, name = N.handler(v, int(m[1], 16) if m else None)
                else: kind, name = N.function(v)
                rep = PREFIX + 'fn::' + name
            else: out.append((s0, e0, None, cl, 'code, no call')); continue
        elif cl == 'c+' and ((callee in ('memory', 'global', 'pointer', 'at', 'Ref') and arg == 0) or re.search(r'(?<![=!<>])=\s*$', before)):
            kind, name = N.data(v); rep = PREFIX + 'var::' + name
        elif cl == 'c':
            kind, name = N.data(v); rep = PREFIX + {'var': 'var::', 'vtable': 'vtable::'}[kind] + name
        else: out.append((s0, e0, None, cl, 'ultra')); continue
        if suf == '' and not int_safe(clean, s0, e0, before, callee, arg): rep = DIALECT['int'] % rep   # an int literal stays an int (signed compares, templates)
        out.append((s0, e0, rep, cl, 'named'))
    return out
SAFE_ARGS = {(c, 0) for c in CALLS_FN0 | {'global', 'Ref', 'pointer', 'memory', 'at'}} | {(c, 1) for c in CALLS_FN1} | \
            {('enter', 2), ('enter', 3), ('leaveTo', 2), ('push', 1), ('trap', 1)}
def int_safe(clean, s0, e0, before, callee, arg):
    """places where 0x... (int) and a uint32_t name give the same code: an address parameter (u32), a plain assignment, case, == / !="""
    if (callee, arg) in SAFE_ARGS: return True
    after = clean[e0:e0 + 8]; stmt = clean[max(clean.rfind(';', 0, s0), clean.rfind('{', 0, s0), clean.rfind('}', 0, s0)) + 1:s0]
    if re.search(r'(?<![=!<>+\-*/%&|^])=\s*$', before) and re.match(r'\s*[;,]', after) and not re.search(r'\bauto\b', stmt) and '?' not in stmt: return True
    if re.search(r'\bcase\s*$', before) and re.match(r'\s*:', after): return True
    if re.search(r'[=!]=\s*$', before) or re.match(r'\s*[=!]=', after): return True
    return False

def rewrite(text, steps):
    parts = []; i = 0
    for s0, e0, rep, cl, why in steps:
        if rep is None: continue
        parts.append(text[i:s0]); parts.append(rep); i = e0
    parts.append(text[i:]); return ''.join(parts)

def call_targets(K):
    """addresses called anywhere in own (call<>(A), callVia(k3, A), enter(c, s, A, back)): function starts even when no names table has them"""
    out = set(); pat = re.compile(r'(?<![\w.>])(?:(?:call|callWith|callRegisters|callFloat|callFloatRegisters|callWithFloat|callPlaced|callPlacedFloat)\s*(?:<[^;()]*>)?\s*\(\s*0x([0-9A-Fa-f]{5,8})u?\b'
                                  r'|(?:callVia|callRegistersVia|callFloatVia|callFloatRegistersVia)\s*(?:<[^;()]*>)?\s*\(\s*\w+\s*,\s*0x([0-9A-Fa-f]{5,8})u?\b'
                                  r'|(?:enter|leaveTo)\s*\(\s*c\s*,\s*[^,()]*(?:\([^()]*\))?[^,()]*,\s*0x([0-9A-Fa-f]{5,8})u?\b)')
    for d in os.listdir(OWN):
        if not os.path.isdir(OWN + '/' + d): continue
        for p in files(d):
            for m in pat.finditer(open(p, encoding='utf-8', errors='replace').read()):
                v = int(m[1] or m[2] or m[3], 16)
                if TEXT <= v < TEXT_END: out.add(v)
    return out | library_targets()

def library_targets():
    """addresses handed to the library templates of own/shared (append<8, FILL, INSERT>, eraseRange<ERASE_BRANCH, STEP, ERASE_ONE> ...) at a place
    the template calls (call(PARAM, ...), or a template that calls it): function starts, even when no names table has them"""
    heads = {}                                                            # template name -> [(param name, is u32)], and its body
    for name in ('library_arrays.h', 'library_trees.h', 'library_objects.h'):
        p = OWN + '/shared/' + name
        if not os.path.exists(p): continue
        t = strip(open(p, encoding='utf-8', errors='replace').read())
        for m in re.finditer(r'template\s*<([^<>]*)>\s*(?:struct|class)?\s*[\w:*&<> ]*?\b(\w+)\s*(?:\(|\{|:)', t):
            params = [x.strip() for x in m[1].split(',') if x.strip()]
            nxt = t.find('template', m.end()); body = t[m.end(): nxt if nxt > 0 else len(t)]
            heads.setdefault(m[2], []).append(([(x.split()[-1], x.split()[0] == 'u32') for x in params], body))
    called = {}                                                           # template name -> set of called positions
    for _ in range(4):                                                    # a template that hands the parameter on to one that calls it
        for tn, variants in heads.items():
            for params, body in variants:
                for i, (pn, isWord) in enumerate(params):
                    if not isWord: continue
                    hit = re.search(r'\b(?:call|callRegisters|callFloat)\w*\s*(?:<[^;()]*>)?\s*\(\s*%s\b' % pn, body)
                    for m in re.finditer(r'\b(\w+)\s*<([^;(){}]*)>', body):
                        args = [a.strip() for a in m[2].split(',')]
                        if pn in args and args.index(pn) in called.get(m[1], ()): hit = True
                    if hit: called.setdefault(tn, set()).add(i)
    out = set()
    for d in ('shared',):
        for p in files(d):
            if not p.endswith('.inc'): continue
            for m in re.finditer(r'\b(\w+)<([^<>]*)>', open(p, encoding='utf-8', errors='replace').read()):
                for i in called.get(m[1], ()):
                    args = [a.strip() for a in m[2].split(',')]
                    if i < len(args) and re.fullmatch(r'0x[0-9A-Fa-f]{5,8}u?', args[i]):
                        v = int(args[i].rstrip('uU'), 16)
                        if TEXT <= v < TEXT_END: out.add(v)
    return out

INCLUDE = '#include "own/exe/addresses.h"   // game::exe::fn / var / vtable: the names of the game\'s addresses (src/game/exe/exe.tsv)'
def apply(args):
    K = Known(); N = Namer(K); extra = call_targets(K); stats = collections.Counter(); changed = 0
    for fo in args:
        for p in files(fo.rstrip('/')):
            text = open(p, encoding='utf-8', errors='replace', newline='').read()
            if 'wrap_fn(' in text or re.search(r'(?<![\w.])set_fn\(', text): stats['skipped file: wrap_fn/set_fn'] += 1; continue   # k3/owners.py reads their numbers
            steps = plan(K, N, p, text, extra)
            for s0, e0, rep, cl, why in steps: stats[(cl, why)] += 1
            new = rewrite(text, steps)
            if new != text: open(p, 'w', encoding='utf-8', newline='').write(new); changed += 1
    n = N.save()
    for k, c in sorted(stats.items(), key=lambda x: str(x[0])): print('  %-40s %d' % (k, c))
    print('name_generated: %d files rewritten, %d new rows in exe.tsv' % (changed, n))

def text_files(paths):
    """for a generator: name the addresses of fresh output files (same rules), new auto rows go to exe.tsv"""
    K = Known(); N = Namer(K); extra = call_targets(K)
    for p in paths:
        t = open(p, encoding='utf-8', errors='replace', newline='').read(); new = rewrite(t, plan(K, N, p, t, extra))
        new = rewrite(new, [(a, b, r, 'e', 'value') for a, b, r in values_plan(K, p, new)])
        if new != t: open(p, 'w', encoding='utf-8', newline='').write(new)
    print('name_generated: %d new rows in exe.tsv' % N.save())

# ---- values (class e): floats written as their bits, vector sizes, negative words
def float_text(v):
    """the shortest float literal whose bits are v, when it is a plain number (1e-6 .. 1e9, at most 7 digits), else None"""
    f = struct.unpack('<f', struct.pack('<I', v))[0]
    if f != f or f in (float('inf'), float('-inf')) or f == 0 or not 1e-6 <= abs(f) <= 1e9: return None
    for d in range(1, 8):
        t = '%.*g' % (d, f)
        if struct.unpack('<f', struct.pack('<f', float(t)))[0] == f:
            if 'e' not in t and '.' not in t: t += '.0'
            return t + 'f'
    return None
def values_plan(K, path, text):
    """[(start, end, replacement)] for numbers of class e whose meaning is clear: floatBits(0.01f), maxItems(12), u32(-28)"""
    clean = strip(text); out = []
    for s0, e0, cl, v, suf, dg in classify(K, path, text):
        if cl != 'e' or dg < 5 or suf not in ('', 'u', 'U'): continue
        ls = clean.rfind('\n', 0, s0) + 1; before = clean[ls:s0]; line = clean[ls:clean.find('\n', e0) if clean.find('\n', e0) >= 0 else len(clean)]
        if line.lstrip().startswith('#') or 'static_assert' in line or before.count('[') > before.count(']'): continue
        if re.search(r'u32\(\s*$', before) and re.match(r'\s*-', clean[e0:e0 + 3]):          # u32(0x15555555 - n) < m: the vector's max_size
            b = next((b for b in range(2, 4097) if 0xFFFFFFFF // b == v), None)
            if b: out.append((s0, e0, (DIALECT['max'] if suf else DIALECT['kept'] % DIALECT['max']) % b)); continue   # an int stays an int: signed overflow rules
        if re.search(r'-\s*$', before) or BITOP.search(before) or BITOP_AFTER.match(clean, e0): continue
        if v >= 0xFFFF0000 and v != 0xFFFFFFFF: rep = DIALECT['neg'] % (0x100000000 - v)          # a negative word (stack, offsets)
        else:
            t = float_text(v) if not mask_shaped(v) else None
            if not t: continue
            rep = DIALECT['float'] % t
        callee, arg = context(clean, s0)
        if suf == '' and v < 0x80000000 and not int_safe(clean, s0, e0, before, callee, arg): rep = DIALECT['int'] % rep
        out.append((s0, e0, rep))
    return out
def values(args):
    K = Known(); n = f = 0; kinds = collections.Counter()
    for fo in args:
        for p in files(fo.rstrip('/')):
            text = open(p, encoding='utf-8', errors='replace', newline='').read(); steps = values_plan(K, p, text)
            if not steps: continue
            parts = []; i = 0
            for s0, e0, rep in steps: parts += [text[i:s0], rep]; i = e0; kinds[rep.split('(')[0] if not rep.startswith('s32(') else rep[4:].split('(')[0]] += 1
            open(p, 'w', encoding='utf-8', newline='').write(''.join(parts) + text[i:]); n += len(steps); f += 1
    print('name_generated values: %d numbers in %d files: %s' % (n, f, dict(kinds)))

# ---- vendor/bsp_src (BSP_SRC: port.py's overlay makes clean/gen_src of it): the files the player build compiles
VENDOR = ROOT + '/vendor/bsp_src/src'
def vendor_files():
    """the files of vendor/bsp_src/src that the last player.py build read (out/player/notes, /sourceDependencies of every compile)"""
    import glob, json
    used = set()
    for f in glob.glob(ROOT + '/out/player/notes/*.json'):
        try: d = json.load(open(f))['Data']
        except (OSError, ValueError, KeyError): continue
        for x in d.get('Includes', []) + [d.get('Source', '')]:
            x = x.replace('\\', '/')
            if '/clean/gen_src/' in x.lower(): used.add(x[x.lower().index('/clean/gen_src/') + len('/clean/gen_src/'):].lower())
    if not used: sys.exit('name_generated vendor: no out/player/notes: build with player.py first')
    out = []
    for dp, _, fs in os.walk(VENDOR):
        for f in fs:
            p = (dp + '/' + f).replace('\\', '/')
            if p[len(VENDOR) + 1:].lower() in used: out.append(p)
    return sorted(out)
def protected(text, rel):
    """spans the overlay must still find as they are: __asm blocks (port.py hashes them), naked functions, the texts of the subst_*.py rules"""
    spans = [(m.start(), m.end()) for m in re.finditer(r'__asm\s*\{[^{}]*\}|__asm\b[^\n]*|_asm\b[^\n]*', text)]
    spans += [(m.start(), m.end()) for m in re.finditer(r'naked[^{;]*\{(?:[^{}]|\{[^{}]*\})*\}', text)]
    spans += [(m.start(), m.end()) for m in re.finditer(r'reinterpret_cast<[^<>;]*(?:<[^<>;]*>[^<>;]*)*>\s*\(\s*0x[0-9A-Fa-f]+u?\s*\)', text)]   # subst_own.py: fn_cast<F>(0x..) -> core_va
    sys.path.insert(0, ROOT + '/src/x64/clean')
    for x in SUBST_RULES(rel): spans += [(m.start(), m.end()) for m in re.finditer(x, text, re.S)]
    return spans
_subst = None
def SUBST_RULES(rel):
    global _subst
    if _subst is None:
        g = {'re': re, 'SUBST': [], 'POST': [], 'os': os, 'sys': sys}
        for f in sorted(os.listdir(ROOT + '/src/x64/clean')):
            if f.startswith('subst_') and f.endswith('.py'):
                try: exec(open(ROOT + '/src/x64/clean/' + f, encoding='utf-8', errors='replace').read(), g)
                except Exception as e: print('subst rules of %s not read: %s' % (f, e))
        _subst = [(a.replace('\\', '/').lower(), x) for a, x, y in g['SUBST']]
    r = rel.replace('\\', '/').lower()
    return [x for a, x in _subst if r.endswith(a)]
STATIC_ARRAY = re.compile(r'\bstatic const(\s+[\w:<>]+\s+\w+(?:\s*\[[^\]]*\])+\s*=\s*\{(?:[^;{}]|\{[^;{}]*\})*\};)')
def vendor(args):
    global PREFIX, DIALECT
    PREFIX = '::game::exe::'                                               # vendor code has namespaces of its own: from the root
    keep_int = set()                                                       # --keep-int FILE: files where an int literal must stay int (the proof found a difference)
    if '--keep-int' in args: keep_int = {l.strip().lower() for l in open(args[args.index('--keep-int') + 1]) if l.strip()}
    stats = collections.Counter(); changed = 0
    global PASTE, VENDOR_ROWS
    VENDOR_ROWS = ('AIP', 'AIH', 'S_', 'ROW')
    PASTE = collections.defaultdict(set)                                   # macro -> the arguments its body pastes (##) or quotes (#): those keep their number
    for dp, _, fs in os.walk(VENDOR):
        for f in fs:
            if f.endswith(('.h', '.hpp', '.cpp', '.inc', '.inl')):
                for m in re.finditer(r'#\s*define\s+(\w+)\(([^)]*)\)((?:[^\n]*\\\n)*[^\n]*)', open(dp + '/' + f, encoding='latin1').read()):
                    ps = [x.strip() for x in m[2].split(',')]
                    for k, x in enumerate(ps):
                        if x and x != '...' and re.search(r'##\s*%s\b|\b%s\s*##|(?<![#\w])#\s*%s\b' % ((re.escape(x),) * 3), m[3]): PASTE[m[1]].add(k)
    files = vendor_files(); hints = collections.defaultdict(set)
    for p in files:                                                        # constexpr uint32_t kAddClock = 0x647B60: the row is called addClock
        for m in re.finditer(r'\b(?:constexpr|const)\s+(?:std::)?u?int(?:32_t|ptr_t)?\s+k([A-Z]\w*)\s*=\s*0x([0-9A-Fa-f]{6,8})u?\s*[;,]', open(p, encoding='latin1').read()):
            hints[int(m[2], 16)].add(m[1][0].lower() + m[1][1:])
    for p in files:                                                        # AIP(0xA28A60, ..., aip_defend_a28a60): the row's function names the address (aip_defend)
        for m in re.finditer(r'\b(?:AIP|AIH|S_|ROW)\s*\(\s*0x([0-9A-Fa-f]{6,8})u?\s*,([^()\n]*(?:\([^()\n]*\)[^()\n]*)*)\)', open(p, encoding='latin1').read()):
            v = int(m[1], 16); names = re.findall(r'\b([A-Za-z_]\w*?)_%x\b' % v, m[2])
            if not names and m[0].lstrip().startswith('ROW'): names = re.findall(r'^\s*([A-Za-z_]\w*)\s*,', m[2])
            if names and v not in hints: hints[v].add(names[0])
    hint = {v: ident(next(iter(n))) for v, n in hints.items() if len(n) == 1}
    rename({(k, v): n for v, n in hint.items() for k in ('fn', 'var')}, files)   # rows named before (fn_647B60) take the constant's name, in own and vendor
    K = Known(); N = Namer(K); extra = call_targets(K); N.hint = hint
    for p in files:
        text = open(p, encoding='latin1', newline='').read()
        if 'wrap_fn(' in text or re.search(r'(?<![\w.])set_fn\(', text): stats['skipped: wrap_fn/set_fn'] += 1; continue
        spans = protected(text, p[len(VENDOR) + 1:])
        DIALECT = {'kept': 'int(%s)', 'int': 'int(%s)' if p[len(VENDOR) + 1:].lower() in keep_int else '%s', 'float': '::game::exe::floatBits(%s)', 'max': '::game::exe::maxItems(%d)', 'neg': 'uint32_t(-%d)'}
        clean = strip(text)
        def pasted(at):                                                    # an argument a macro pastes or quotes (MG_KIND_##addr): keep the number
            c, k = context(clean, at); return c in PASTE and k in PASTE[c]
        steps = [st for st in plan(K, N, p, text, extra) if not any(a <= st[0] < b for a, b in spans) and not pasted(st[0])]
        steps += [(a, b, r, 'e', 'value') for a, b, r in values_plan(K, p, text) if not any(x <= a < y for x, y in spans) and not pasted(a)]
        steps.sort(key=lambda st: st[0])
        for s0, e0, rep, cl, why in steps: stats[(cl, 'named' if rep else why)] += 1
        new = rewrite(text, steps)
        # a static const array of names is no longer folded into the code by MSVC (it was with numbers): constexpr keeps it folded
        new = STATIC_ARRAY.sub(lambda m: 'static constexpr' + m[1] if '::game::exe::' in m[1] else m[0], new)
        if new != text: open(p, 'w', encoding='latin1', newline='').write(new); changed += 1
    n = N.save()
    for k, c in sorted(stats.items(), key=lambda x: str(x[0])): print('  %-40s %d' % (k, c))
    print('name_generated vendor: %d files rewritten, %d new rows in exe.tsv' % (changed, n))

def dedupe():
    """after a merge: an address with a hand name (a row above the auto block) keeps only that name; the generated folders are rewritten to it"""
    lines = open(TSV, encoding='utf-8').read().split('\n'); i = next(k for k, l in enumerate(lines) if l.startswith('# auto names'))
    hand = {}
    for l in lines[:i]:
        f = l.split('\t')
        if len(f) > 2 and not l.startswith('#'): hand.setdefault((f[0], int(f[1], 16)), f[2])
    swap = {}; keep = []
    for l in lines[i + 1:]:
        f = l.split('\t')
        if len(f) < 3: keep.append(l); continue
        v = int(f[1], 16); old = PREFIX + {'fn': 'fn::', 'var': 'var::', 'vtable': 'vtable::'}[f[0]] + f[2]
        if (f[0], v) in hand: swap[old] = PREFIX + f[0] + '::' + hand[(f[0], v)]; continue
        if f[0] == 'var' and ('vtable', v) in hand: swap[old] = PREFIX + 'vtable::' + hand[('vtable', v)]; continue
        keep.append(l)
    if not swap: print('name_generated: no auto row has a hand name now'); return
    pat = re.compile('(?:' + '|'.join(re.escape(k) for k in sorted(swap, key=len, reverse=True)) + r')(?![\w:])'); n = 0
    for d in sorted(os.listdir(OWN)):
        if not d.startswith(('generated_', 'lanec_')): continue
        for p in files(d):
            t = open(p, encoding='utf-8', errors='replace', newline='').read(); u = pat.sub(lambda m: swap[m[0]], t)
            if u != t: open(p, 'w', encoding='utf-8', newline='').write(u); n += 1
    # the hand-written code and the tests' plants use the auto name too (25.12: rdata_CE3784 went, disk_streams.cpp and pcore_port.h still had it): the same names
    # there, written as short as each file writes them (exe::var::.., ::game::exe::var::..); an auto name some file still has in another form keeps its row
    short = {k[len(PREFIX):]: v[len(PREFIX):] for k, v in swap.items()}
    pat = re.compile(r'(\bexe::)(' + '|'.join(re.escape(k) for k in sorted(short, key=len, reverse=True)) + r')(?![\w:])')
    last = {k.split('::')[-1]: k for k in short}; bare = re.compile(r'\b(?:' + '|'.join(re.escape(k) for k in last) + r')\b'); left = {}
    import subprocess
    for x in subprocess.run(['git', 'grep', '-lwE', '|'.join(last), '--', 'src', 'tools/checks', ':!*/_retired/*', ':!src/game/exe', ':!*/addresses.h'], cwd=ROOT, capture_output=True, text=True).stdout.split('\n'):
        p = ROOT + '/' + x
        if not x.endswith(('.cpp', '.h', '.inl', '.inc', '.tsv', '.py')): continue
        t = open(p, encoding='utf-8', errors='surrogateescape', newline='').read(); u = pat.sub(lambda m: m[1] + short[m[2]], t)
        if u != t: open(p, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(u); n += 1
        for m in bare.findall(u): left.setdefault(last[m], p)
    if left:
        keep = [l for l in lines[i + 1:] if l in set(keep) or len(l.split('\t')) > 2 and {'fn': 'fn::', 'var': 'var::', 'vtable': 'vtable::'}[l.split('\t')[0]] + l.split('\t')[2] in left]
        print('name_generated: %d auto rows stay, their name is used in another form: %s' % (len(left), ', '.join('%s in %s' % (k, v[len(ROOT) + 1:]) for k, v in sorted(left.items()))[:600]))
    open(TSV, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines[:i + 1] + keep))
    print('name_generated: %d auto rows gave way to hand names, %d files rewritten' % (len(swap) - len(left), n))

if __name__ == '__main__':
    a = sys.argv[1:]
    if not a: sys.exit(__doc__ if False else 'use: name_generated.py census|apply|text|list')
    if a[0] == 'census': r = [x for x in a[1:] if x.startswith('--root=')]; census([x for x in a[1:] if not x.startswith('--root=')], r[0][7:] if r else None)
    elif a[0] == 'list': listing(a[1], a[2])
    elif a[0] == 'apply': apply(a[1:])
    elif a[0] == 'text': text_files(a[1:])
    elif a[0] == 'dedupe': dedupe()
    elif a[0] == 'values': values(a[1:])
    elif a[0] == 'vendor': sys.exit('name_generated vendor: retired 18/12 (one tree). The player compiles src/game through src/game/vendor_map.tsv; run this naming over src/game files directly.')
    else: sys.exit('unknown step %s' % a[0])
