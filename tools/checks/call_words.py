"""call_words.py - EVERY call of our C++ into a function of the exe hands over as many stack words as that function takes away (its ret n), or, for a plain ret, as many as it reads.

One word too few and the function reads a chance word of the stack: 24.12, geometry(model, {0, 0}) + part(mesh) for the exe's geometry(model, 0) + part(mesh, 0),
16 of 31 flights stopped. The helpers put esp back themselves, so nothing else tells. One word too many is a hit, too: it is nearly always the word the NEXT call lacks.
Read: every source file the player's units include (modules.json + their include lines). Forms: helpers with a {word list} (call, callVia, callRegisters, callFloat, call_v ...),
helpers with plain arguments (thiscall<R, VA>, This, Cdecl ...), casts to a function type, wrappers that hand on a pack, and virtual calls (a slot is judged against all tables
of the exe that have it, and against what the exe's own function of the row does at that slot: only a count that NONE of them has is a hit).
Taken words: tools/checks/call_words.tsv, frozen from the exe by --freeze (src/x64/tests/argcount/words.py, 8 minutes). What cannot be judged is counted with its reason, --list names every place.

  python -B tools/checks/call_words.py [--selftest] [--list] [--freeze EXE]"""
import collections, concurrent.futures, functools, json, os, re, subprocess, sys

R = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')).replace('\\', '/'); X64 = R + '/src/x64/'; TABLE = R + '/tools/checks/call_words.tsv'
POOL = 'reads no word; the three words are those of the next line, ReturnBlock, which gets them itself, too'
SPARE = 'reads no word; the exe has the word of the next call (the angle, the step) on the stack already, and that call gets it itself here, too'
KNOWN = {     # (file, function or slot, words given): looked at in the exe, right or harmless
    ('own/ai/bot_state_strafe_go_away_tick.cpp', 'BSP_BotCondition_PointOffNose_Construct', 1): 'takes 4: the point (3 words) is made in place on the stack, the plane is the one word in the list',
    ('own/menu/hud_pause_multi_screen_on_confirm.cpp', 'raise', 8): 'takes 11: a String (2 words) and a 1 are made in place on the stack above the 8 in the list',
    ('own/camera_input/mov_cam_enter_mode.cpp', 'fn_7A4E10', 2): 'takes 1: the index behind it is the word of the next call, 418170, which gets it itself, too',
    ('own/planes/plane_send_create_message.cpp', 'BSP_Replication_BuildSyncDelta', 17): 'a list of (distance, ticks) pairs up to FLT_MAX: 7BD333 pushes 17 words and takes 0x44 bytes back',
    ('own/ships/landing_troop_group_tick.cpp', 'slot 24Ch', 2): '4A315A pushes 1 and the place: 2 words; the tables of ships that have this slot are cut short in call_words.tsv',
    ('own/generated_scene/xscene4c6890e_01.cpp', 'slot 17Ch', 7): '4C69BA..4C69EC pushes the same 7 words; the table of this session class is cut short in call_words.tsv',
    ('own/generated_network/xnetwork5e5b30f_01.cpp', 'slot 17Ch', 7): '5E6302, the same call as in 4C6890: 7 words',
    ('own/lanec_physics/xphysicsc5a850_lc2_calls.h', 'BSP_DynSap_RebuildRadixPairs_00C54DA0', 1): 'the exe jumps there from C5A85D with its own word still on the stack; nobody reads it',
    ('own/scene/step_jobs.cpp', 'space', 1): 'reads no word; the step is the word of the next call, 98BDB0, which never reads it (next line)',
    ('own/scene/step_jobs.cpp', 'BSP_SpatialIndex_RefreshMovedNodes', 0): 'ret 4, but its body (98BDB0..98BDD5) never reads that word',
    ('game/ai/ai/a3_tasks/ports_states.h', 'BSP_BotTask_CommandedHeading', 1): SPARE,
    ('game/physics/physics_port/src/phy_port3.h', 'BSP_Unit_CountRemainingOrdnanceRounds', 1): SPARE,
    ('game/physics/physics_port/src/phy_port4.h', 'BSP_Unit_CountDevices25Ready', 1): SPARE, ('game/physics/physics_port/src/phy_port4.h', 'BSP_Unit_TorpedoStockTotal', 1): SPARE,
    **{('own/' + f, 'BSP_SizedStoragePool_GetSingleton', 3): POOL for f in ('mission/load_resolve_table_ref_by_string_key.cpp', 'ocean/height_passes.cpp', 'render/foliage_system_set_bush_texture_name.cpp',
                                                                             'render/shader_text_line.h', 'script/lua_binding_get_player_act_weapon.cpp')}}

# ---- helpers. name: how many plain arguments stand between the function and its words (self, edx); the words are the {list} behind the function, or, for PLAIN, the arguments
LIST = dict(dict.fromkeys('callRegisters callRegistersVia callFloatRegisters callFloatRegistersVia callr callrf call_x cr call_edx'.split(), 2), **dict.fromkeys('library callGame gcall enter callReplaced'.split(), 0))
SECOND = {'callWith', 'callWithFloat', 'enterWith'}          # (function, {registers}, {words})
PLAIN = {'This': 1, 'ExeThis': 1, 'method': 1, 'Call': 2, 'CallF': 2, 'Fast': 2, 'ExeFast': 2, 'Cdecl': 0, 'ExeCdecl': 0, 'Std': 0, 'ExeStd': 0}
TYPED = {'thiscall': 1, 'fastcall': 2, 'cdecl_': 0, 'stdcall_': 0}      # <R, VA>(...)
SLOTS = {'callVirtual': 4, 'callVirtualFloat': 4, 'vcall': 1, 'Virtual': 1}      # slot number * 4 or byte offset
FOREIGN = {'callInterface', 'device', 'system', 'callImport', 'callImported', 'imp_v', 'iat_call', 'iat_call1', 'Iat', 'Import'}      # Direct3D, Windows
CARRIED = {'leaveTo', 'CALLD', 'CALLI', 'CALLF', 'TAILD', 'TAILI', 'TAILF', 'callx', 'callPlaced', 'callPlacedFloat', 'callWithValue'}
BASE = {'call', 'callVia', 'callFloat', 'callFloatVia', 'call_v', 'call_i', 'call_d', 'call_f', 'callf', 'tail', 'icall'}
NAMES = BASE | set(LIST) | SECOND | set(PLAIN) | set(TYPED) | set(SLOTS) | FOREIGN | CARRIED


def strip(t):
    """comments and the inside of texts blanked, same length and lines"""
    f = lambda m: re.sub(r'[^\n]', ' ', m[0]) if m[0][0] == '/' else '"' + ' ' * (len(m[0]) - 2) + '"'
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', f, t, flags=re.S)


def close(t, i):
    """i at a bracket -> the place behind its partner"""
    n = 0; pair = {'(': '()', '{': '{}', '<': '<>', '[': '[]'}[t[i]]
    for m in re.compile('[%s]' % re.escape(pair)).finditer(t, i):
        if m[0] == pair[0]: n += 1
        elif not (m[0] == '>' and t[m.start() - 1] == '-'):
            n -= 1
            if n == 0: return m.end()
    return None


ANGLE = re.compile(r'(?<=\w)<([\w:\s*&,.()+-]*)>(?=\s*[({:>,)&*]|\s+\w)')
def pieces(s):
    """the arguments in s; commas inside <types> do not count"""
    while True:
        q = ANGLE.sub(lambda m: '\1' * len(m[0]), s)
        if q == s: break
        s = q
    out = ['']; n = 0
    for ch in s:
        if ch in '({[': n += 1
        elif ch in ')}]': n -= 1
        if ch == ',' and n == 0: out.append('')
        else: out[-1] += ch
    out = [x.strip() for x in out]
    return [] if out == [''] else out


class Several(set): """a name with several addresses in sight"""


class Tree:
    """the source files of the player's units and what their names stand for"""
    def __init__(self, over={}):
        self.over = over; staged = {}
        for l in open(R + '/src/game/vendor_map.tsv', encoding='utf-8'):
            if l[0] != '#': a, b = l.rstrip('\n').split('\t'); staged['gen_src/' + a] = b
        for r in ('clean', 'runtime', 'eh', 'imports', 'd3d9', 'patches', 'boot'):
            for d, _, fs in os.walk(X64 + r):
                d = d.replace('\\', '/')[len(X64):]
                if '/gen_src' in d or '/obj' in d or re.search(r'/tests?(/|$)', d): continue
                for x in fs:
                    if x.endswith(('.cpp', '.h', '.inc', '.c')): staged[(d + '/' + x)[6 if r == 'clean' else 0:]] = 'src/x64/' + d + '/' + x
        tails = collections.defaultdict(list)
        for s in staged: tails[s.rsplit('/', 1)[-1].lower()].append(s)
        units = json.load(open(X64 + 'clean/modules.json', encoding='utf-8')); todo = [s for s in staged if s.endswith('.cpp') and not s.startswith(('gen_src/', 'own/')) and s.count('/') < 2]
        for u in units.values(): todo += [os.path.normpath(x).replace('\\', '/') for x in (['own/' + u['own']] if 'own' in u else []) + ['gen_src/' + x if not x.startswith('..') else x[3:] for x in [u.get('src')] * ('src' in u) + u.get('extra', [])]]
        self.text = {}; self.incl = {}; self.lost = [s for s in todo if s not in staged]; todo = [s for s in todo if s in staged]
        with concurrent.futures.ThreadPoolExecutor(16) as pool:      # a wave of files, then the files they include
            while todo:
                wave = {staged[s]: s for s in todo if staged[s] not in self.text}; todo = []
                for f, raw in zip(wave, pool.map(self.read, wave)):
                    self.text[f] = strip(raw); inc = self.incl[f] = []
                    for m in re.finditer(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"', raw, re.M):
                        w = os.path.normpath(os.path.join(os.path.dirname(wave[f]), m[1])).replace('\\', '/')
                        if w in staged: hit = [w]
                        else: q = re.sub(r'^(?:\.\./)+', '', m[1]).lower(); hit = [x for x in tails.get(q.rsplit('/', 1)[-1], ()) if ('/' + x.lower()).endswith('/' + q)]
                        inc += [staged[x] for x in hit]; todo += hit
        self.fn = collections.defaultdict(set)      # last name -> {(namespaces, address)} of own/exe/addresses.h
        stack = []
        for l in self.read('src/x64/clean/own/exe/addresses.h').splitlines():
            m = re.match(r'\s*(?:inline )?namespace ([\w:]+)', l)
            if m and '{' in l: stack.append(m[1])
            m = re.search(r'constexpr uint32_t (\w+) = 0x([0-9A-Fa-f]+)', l)
            if m: self.fn[m[1]].add(('::'.join(stack), int(m[2], 16)))
            if re.match(r'\s*\}', l) and stack: stack.pop()
        self.text.pop('src/x64/clean/own/exe/addresses.h', None); self.const = collections.defaultdict(dict); self.alias = collections.defaultdict(dict); self.rows = {}
        for f in self.text: self.names(f)

    def names(self, f):
        t = self.text[f]
        for m in re.finditer(r'\b([A-Za-z_]\w*)\s*=\s*((?:static_cast<\w+>\(|int\(|u32\()?(?:0[xX][0-9A-Fa-f]+|\d+|(?:::)?\w+(?:::\w+)*)[uU]?\)?(?:\s*\+\s*(?:0x[0-9A-Fa-f]+|\d+)[uU]?)?)\s*[,;}\n]', t): self.const[m[1]].setdefault(f, m[2])
        for m in re.finditer(r'#[ \t]*define[ \t]+(\w+)[ \t]+\(?((?:0[xX][0-9A-Fa-f]+|(?:::)?\w+::[\w:]+)[uU]?)\)?', t): self.const[m[1]].setdefault(f, m[2])
        for m in re.finditer(r'\benum\b[^;{}()]*\{([^{}]*)\}', t):
            n = 0
            for x in pieces(m[1]):
                q = re.fullmatch(r'(\w+)\s*(?:=\s*(.+))?', x, re.S)
                if q and q[2]: n = int(q[2].rstrip('uU'), 0) if NUMBER.match(q[2]) else None
                if q and n is not None: self.const[q[1]].setdefault(f, str(n)); n += 1
        for m in re.finditer(r'\bnamespace\s+(\w+)\s*=\s*(?:::)?([\w:]+)\s*;', t): self.alias[f][m[1]] = m[2]

    def row(self, f, at):
        """the exe function that the C++ function around this place stands for ({EXE_ROW(..), .., GAME_MEMBER(NAME)} in the same file), or None"""
        if f not in self.rows:
            t = self.text[f]; out = self.rows[f] = []; name = {}
            for m in re.finditer(r'\{\s*(?:EXE_ROW\(\s*([\w:]+)\s*\)|(0x[0-9A-Fa-f]+))\s*,[^{}]{0,200}?\bGAME_(?:MEMBER|METHOD|REGISTERS|STDCALL|CDECL)\(\s*&?(?:\w+::)*(\w+)', t):
                v = self.value(m[1] or m[2], f)
                if isinstance(v, set) and len(v) == 1: name[m[3]] = min(v)
            if name: out += [(d.start(), close(t, d.end() - 1) or 0, name[d[1]]) for d in re.finditer(r'\b(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?\{', t) if d[1] in name]
        return next((v for a, b, v in self.rows[f] if a <= at < b), None)

    def read(self, f): return self.over[f] if f in self.over else open(R + '/' + f, encoding='utf-8', errors='replace').read()

    @functools.lru_cache(None)
    def fields(self):
        """{name: {(file, words)}} of the declarations of a type in SIZES"""
        out = collections.defaultdict(set); one = re.compile(r'\b(%s)\s+(\w+)\s*(?:\{\s*\})?\s*;' % '|'.join(SIZES))
        for f, t in self.text.items():
            for m in one.finditer(t): out[m[2]].add((f, SIZES[m[1]]))
        return out

    @functools.lru_cache(None)
    def seen(self, f):
        """f and every file it includes"""
        out = {f}; todo = [f]
        while todo:
            for x in self.incl.get(todo.pop(), ()):
                if x not in out: out.add(x); todo.append(x)
        return out

    def pick(self, d, f):
        """d {file: value} of a name: the value that file f sees"""
        if f in d: return {d[f]}
        s = self.seen(f); return {v for g, v in d.items() if g in s} or set(d.values())

    def value(self, x, f, depth=0):
        """the numbers an expression can be (more than one: ? :), or a reason as text"""
        x = x.strip()
        while True:
            y = re.sub(r'^(?:\w+\x01+|int|u32|uint32_t|uintptr_t|::u32|x32::u32)\s*(?=\()', '', x)
            y = re.sub(r'^\(\s*(?:u32|uint32_t|int|uintptr_t|x32::u32)\s*\)\s*', '', y)
            if y.startswith('(') and close(y, 0) == len(y): y = y[1:-1]
            y = y.strip()
            if y == x: break
            x = y
        if re.fullmatch(r'(?:0[xX][0-9A-Fa-f]+|\d+)[uU]?[lL]*', x): return {int(x.rstrip('uUlL'), 0)}
        m = re.fullmatch(r'[^?]+\?([^?]+):(?!:)([^?]+)', x) or re.fullmatch(r'[^?]+\?((?:[^?:]|::)+)(?<!:):(?!:)([^?]+)', x)
        if m:
            a, b = self.value(m[1], f, depth), self.value(m[2], f, depth); return a | b if isinstance(a, set) and isinstance(b, set) else 'the function is a value of the program'
        m = re.fullmatch(r'(.+?)\s*([+*/])\s*(0x[0-9A-Fa-f]+|\d+)[uU]?', x)
        if m and '(' not in m[1]:
            a = self.value(m[1], f, depth); n = int(m[3], 0); return {v + n if m[2] == '+' else v * n if m[2] == '*' else v // n for v in a} if isinstance(a, set) else a
        if WINDOWS.search(x): return 'a function of Windows, read from the import table'
        if not re.fullmatch(r'(?:::)?\w+(?:::\w+)*', x) or depth > 6: return 'the function is a value of the program'
        path = x.strip(':').split('::'); head = self.alias[f].get(path[0]) if len(path) > 1 else None
        if len(path) > 1 and not head:
            for g in self.seen(f):
                if path[0] in self.alias.get(g, ()): head = self.alias[g][path[0]]; break
        full = (head.split('::') if head else path[:1]) + path[1:]; space = '::' + '::'.join(full[:-1]) + '::'
        c = {v for p, v in self.fn.get(full[-1], ()) if len(full) > 1 and ('::' + p + '::').endswith(space)}
        if len(c) == 1: return c
        if len(c) > 1: return Several(c)
        d = self.const.get(path[-1])
        if d:
            out = set()
            for e in self.pick(d, f):
                if e.strip() == x: continue
                v = self.value(e, f, depth + 1)
                if not isinstance(v, set): return v
                out |= v
            if out: return out if len(out) == 1 else Several(out)
        c = {v for p, v in self.fn.get(path[-1], ())}
        return c if len(c) == 1 and ('fn' in path or 'exe' in path) else 'the function is a value of the program'


WINDOWS = re.compile(r'\bimported(?:Function)?\(|\bglobal_CE2|var::imports::|\bk?I[Aa][Tt]_?[A-Z]\w*\)')
CAST = re.compile(r'\(\s*__(thiscall|fastcall|stdcall|cdecl)\s*\*\s*\)\s*\(([^()]*)\)\s*>\s*\(')
SIZES = {'NativeString': 2, 'String': 2, 'StdString': 7, 'Vec2': 2, 'Vec3': 3, 'double': 2, 'uint64_t': 2, 'u64': 2, 'PageList': 4, 'DebugRow': 9, 'Member': 4}      # by value they take more than one word
NUMBER = re.compile(r'(?:0[xX][0-9A-Fa-f]+|\d+)[uU]?$')


def spread(a, t, at, tree, f):
    """plain arguments as stack words: a variable of a larger type (its nearest declaration before the call; for object->name the field's) counts for all its words"""
    out = []; back = t[max(0, at - 6000):at] if a else ''
    def kind(name):      # (type, pointer) of a variable
        for d in reversed(list(re.finditer(r'\b%s\b\s*(?=[;,){=\[])' % name, back))):
            n = 0; h = back[max(0, d.start() - 300):d.start()]; q = re.split(r'[;{}(]', h)[-1].split(',')
            z = re.fullmatch(r'\s*(?:const\s+)?(\w+)(?:\s+(?:const\s+)?|\s*([*&]+)\s*(?:const\s+)?)', q[-1])                   # const NativeString& NAME
            if not z and len(q) > 1 and not q[-1].strip(): z = re.fullmatch(r'\s*(?:const\s+)?(\w+)\s+()\w+.*', q[0], re.S)     # NativeString first, NAME
            if not z: z = re.fullmatch(r'\s*(?:const\s+)?(\w+)\s+()\w+\s*=.*,\s*', re.split(r'[;{}]', h)[-1], re.S)           # Vec3 first = f(..), NAME
            if not z or z[1] in ('return', 'else', 'case'): continue
            for ch in re.findall('[{}]', back[d.end():]):
                n += 1 if ch == '{' else -1
                if n < 0: break
            if n >= 0: return z[1], '*' in (z[2] or '')      # not in a block that is closed again
    for x in a:
        n = 1; m = re.fullmatch(r'([A-Za-z_]\w*)(?:\[\w+\])?', x); q = re.fullmatch(r'(?:(\w+)|\w+(?:(?:->|\.)\w+)+)(?:->|\.)(\w+)', x)
        if q:
            own = kind(q[1]) if q[1] else None; body = own and re.search(r'\bstruct\s+%s\s*\{' % own[0], t)
            if not body or re.search(r'\b(?:%s)\s+%s\b' % ('|'.join(SIZES), q[2]), t[body.start():close(t, body.end() - 1)]):
                z = {k for g, k in tree.fields().get(q[2], ()) if g in tree.seen(f)}; n = min(z) if len(z) == 1 else 1
        elif m: z = kind(m[1]); n = SIZES.get(z[0], 1) if z and not z[1] else 1
        out += [x] * n
    return out


def slot_of(x):
    """byte offset text of a function read from a table: vfn(e, object, OFFSET), m32(m32(object) + OFFSET)"""
    m = re.fullmatch(r'(?:\w+(?:::|\.))*(?:vfn|vf|vslot|vfunc|virt|vt_fn|vt)\s*\((.*)\)', x, re.S)
    if m: a = pieces(m[1]); return a[-1] if len(a) > 1 else None
    m = re.fullmatch(r'(?:\w+(?:::|\.))*(?:u32|m32|r32|rd|U|M|global\x01+|at\x01+)\s*\((.*)\+([^+()]+)\)', x, re.S)
    if m: return m[2].strip()
    m = re.fullmatch(r'u32\((?:\w+->)*v?table\d*->field_([0-9A-F]+)\)', x)
    if m: return '0x' + m[1]
    if re.fullmatch(r'(?:\w+(?:::|\.))*(?:u32|m32|r32|U|M)\s*\((?:\w+(?:::|\.))*(?:u32|m32|r32|U|M)\s*\([^()]*\)\)', x): return '0'
    return None


def wrappers(tree, files=None):
    """{name: {file: (function expression, plain parameters before the pack, words beside the pack or None for a {list} parameter)}}: a function that hands its arguments on to one fixed function"""
    out = collections.defaultdict(dict)
    for f in files or tree.text:
        t = tree.text[f]
        if '...' in t:
            for m in re.finditer(r'template\s*<[^;{}]*?\.\.\.\s*\w*>\s*[^;{}()=]*?\b(\w+)\s*\(([^(){}]*)\)\s*(?:const\s*)?\{', t):
                e = close(t, m.end() - 1); body = t[m.end():e and e - 1]; par = pieces(m[2])
                if e and par and '...' in par[-1] and len(body) < 1500:
                    c = [x for x in calls(tree, f, body) if x[4] is not None and any('...' in w for w in x[4])]
                    if len(c) == 1: out[m[1]][f] = (c[0][3], len(par) - 1, len(c[0][4]) - 1, c[0][2])
        if 'initializer_list<' in t:
            for m in re.finditer(r'\b(\w+)\s*\(([^(){}]*initializer_list<[\w:]+>\s*(\w+)[^(){}]*(?:=\s*\{\})?[^(){}]*)\)\s*(?:const\s*)?\{', t):
                e = close(t, m.end() - 1); body = t[m.end():e and e - 1]
                if e and len(body) < 1500:
                    c = [x for x in calls(tree, f, body) if x[4] is None and x[5] == 'words in a variable: ' + m[3] and isinstance(tree.value(x[3], f), set)]
                    if len(c) == 1: out[m[1]][f] = (c[0][3], None, 0, c[0][2])
    return out


def calls(tree, f, t, wrap={}):
    """every call in text t of file f: (place, helper, 'd' address / 'v' byte offset / 'n' slot number / 'x' not of the exe, function expression, [words] or None, reason)"""
    names = NAMES | set(wrap)
    for m in re.finditer(r'\b([A-Za-z_]\w*)\s*(?=[<(])', t):
        n = m[1]; i = m.end(); ta = []
        if n not in names:
            if t[i] == '(' and n in X87: yield m.start(), n, 'x', '', None, 'numbers on the x87 stack, no words'
            elif t[i] == '(' and n not in OTHER:      # any other helper: {words} behind a function of the exe
                q = t.find('fn::', i, i + 120)
                if q > 0 and '{' in t[q:q + 200]:
                    e = close(t, i); a = pieces(t[i + 1:e - 1]) if e else []; k = next((k for k, x in enumerate(a[:3]) if re.fullmatch(r'(?:::)?(?:\w+::)*fn::[\w:]+', x)), None)
                    b = [x for x in a[(k or 0) + 1:] if x.startswith('{')] if k is not None else []
                    if b and not re.match(r'\s*(?:const\s*)?\{', t[e:e + 12]): yield m.start(), 'other {}', 'd', a[k], pieces(b[0][1:-1]), n
            continue
        if t[i] == '<':
            e = close(t, i)
            if not e or t[e:e + 1] != '(': continue
            ta = pieces(t[i + 1:e - 1]); i = e
        e = close(t, i)
        if not e: yield m.start(), n, 'd', '', None, 'the brackets do not close'; continue
        if re.match(r'\s*(?:const\s*)?(?:noexcept\s*)?(?:->[^{;]*)?\{', t[e:e + 60]) and re.search(r'[\w>&*]\s+[*&]*(?:\w+::)*$', t[max(0, m.start() - 60):m.start()]) and not re.search(r'\b(?:return|else)\s+$', t[:m.start()][-12:]): continue      # a definition
        lead = t[max(0, m.start() - 40):m.start()]
        a = pieces(t[i + 1:e - 1])
        if re.search(r'\b(?:u32|uint32_t|double|float|void|auto|R|T|bool)\s+$', lead) and a and re.match(r'(?:const\s+)?(?:\w+::)*\w+[&*]?\s+[&*]?\w+$', a[0]): continue      # a declaration
        if n in FOREIGN: yield m.start(), n, 'x', '', None, 'a function of Windows, Direct3D or another library'; continue
        if n in wrap and n not in NAMES:
            d = wrap[n]; w = tree.pick(d, f) if f in d or any(g in tree.seen(f) for g in d) else set()
            if len(w) != 1:
                if w: yield m.start(), 'wrapper', 'd', n, None, 'several wrappers of this name are in sight'
                continue
            x, before, extra, kind = next(iter(w))
            if before is None: b = [y for y in a if y.startswith('{')]; yield m.start(), 'wrapper', kind, (x, d), pieces(b[0][1:-1]) if b else [], ''
            else: yield m.start(), 'wrapper', kind, (x, d), spread(a[before:], t, m.start(), tree, f) + ['0'] * extra, ''
            continue
        if n in TYPED:
            if len(ta) > 1: yield m.start(), n, 'd', ta[1], spread(a[TYPED[n]:], t, m.start(), tree, f), ''
            continue
        if n == 'vcall' and len(ta) > 1: yield m.start(), n, 'v', ta[1], spread(a[1:], t, m.start(), tree, f), ''; continue
        if n == 'Virtual': yield m.start(), n, 'v', a[1] if len(a) > 1 else '', a[2:], ''; continue
        if n in SLOTS:
            p = [x for x in a if not x.startswith('{')]; b = [x for x in a if x.startswith('{')]; p = p[1:] if p and p[0] in ('c', 'd.c', '*c') else p
            yield m.start(), n, 'n', p[1] if len(p) > 1 else '', None if len(p) > 2 else pieces(b[0][1:-1]) if b else [], 'words in a variable: ' + p[2] if len(p) > 2 else ''; continue
        if n in CARRIED or n == 'enter' and len(a) == 4 and not any(x.startswith('{') for x in a): yield m.start(), n, 'x', '', None, "machine-made text that carries the exe's own stack (push and esp as in the exe)"; continue
        if n in PLAIN: 
            if a: yield m.start(), n, 'd', a[0], spread(a[PLAIN[n] + 1:], t, m.start(), tree, f), ''
            continue
        if n == 'enter' and any(x.startswith('[') for x in a):      # enter(c, {words}, self, [&] { x32::call(c, FUNCTION); })
            q = re.search(r'(?:x32::call|core_fn)\(\s*(?:c\s*,\s*)?([\w:]+)', a[-1]); b = [x for x in a if x.startswith('{')]
            yield m.start(), 'enter with a body', 'd', q[1] if q else '', pieces(b[0][1:-1]) if b else [], ''; continue
        if n == 'call' and lead.endswith('x32::'):
            if not re.search(r'\benter\(c, \{[^;]*$', t[max(0, m.start() - 200):m.start()]): yield m.start(), 'x32::call', 'x', '', None, 'a bare x32::call: the stack is laid by hand before it'
            continue
        # (cpu / environment / direct target), function, self.., {words}
        k = 0
        while k < len(a) - 1 and (a[k] in ('c', '*c', 'd.c', 'e', 'm', 'g', 'env', 'M_', 'q', 'cpu()', 'game::cpu()', 'THISCALL', 'CDECL') or re.match(r'(?:::)?(?:x32::)?k3a?_|x32::Fn|nullptr$', a[k])): k += 1
        if not a: continue
        if n.endswith('Via') and k == 0 and len(a) > 1: k = 1
        rest = a[k + 1:]; b = [x for x in rest if x.startswith('{')]; plain = [x for x in rest if not x.startswith('{')]; allow = LIST.get(n, 1)
        if n in SECOND: b = b[1:]
        if b: yield m.start(), n, 'd', a[k], pieces(b[0][1:-1]), ''
        elif len(plain) >= 3 and NUMBER.match(plain[2]) and allow < 3: yield m.start(), n + ' (list, n)', 'd', a[k], ['?'] * int(plain[2].rstrip('uU'), 0), ''
        elif len(plain) > allow: yield m.start(), n, 'd', a[k], None, 'words in a variable: ' + plain[allow]
        else: yield m.start(), n, 'd', a[k], [], ''
    for m in CAST.finditer(t):
        e = close(t, m.end() - 1)
        if not e: continue
        while t[e:e + 1] == ')': e += 1
        if t[e:e + 1] != '(': continue
        p = [x for x in pieces(m[2]) if x != 'void']; skip = {'thiscall': 1, 'fastcall': 2}.get(m[1], 0); w = []
        for x in p[skip:]: w += [x] * (2 if re.match(r'(?:const\s+)?(?:double|u64|uint64_t|int64_t)\b(?!\s*\*)', x) else 1)
        x = t[m.end():close(t, m.end() - 1) - 1]
        yield m.start(), 'cast __' + m[1], 'd', x, w, ''
OTHER = {'EXE_ROW', 'if', 'while', 'for', 'switch', 'S_', 'int'}; X87 = {'fpuCall'}


def table():
    """call_words.tsv -> {function: code}, {byte offset: {words}}, {(function, byte offset): {words}}"""
    taken = {}; slots = {}; inside = {}
    for l in open(TABLE, encoding='utf-8'):
        q = l.rstrip('\n').split('\t')
        if q[0] == 'slot': slots[int(q[1], 16)] = {int(x.split('*')[0]) for x in q[2].split()}
        elif q[0] == 'in':
            for x in q[2].split(): o, n = x.split(':'); inside[int(q[1], 16), int(o, 16)] = {int(y) for y in n.split(',') if y}
        elif l[0] != '#': taken.update((int(a, 16), q[0]) for a in q[1].split())
    return taken, slots, inside


def judge(tree, f, wrap, T):
    """-> [(line, form, 'ok' | 'fits' | 'hit' | 'no', name of the function, address, taken, given, reason)]"""
    t = tree.text[f]; taken, slots, inside = T; line = 1; last = 0; out = []
    for at, form, kind, x, w, why in sorted(calls(tree, f, t, wrap), key=lambda c: c[0]):
        line += t.count('\n', last, at); last = at; g = f; name = ''
        def say(verdict, why='', va=0, need=''): out.append((line, form, verdict, name or str(x)[:70], va, need, len(w or ()), why))
        if kind == 'x': say('no', why); continue
        if isinstance(x, tuple): d = x[1]; x = x[0]; g = f if f in d else next(q for q in d if q in tree.seen(f))
        x = x.replace('\x01', ''); name = x if len(x) < 90 else x[:90]
        if w is None: say('no', why.split(':')[0]); continue
        if any('...' in y for y in w): say('no', 'a pack handed on: judged where the wrapper is called'); continue
        s = slot_of(x) if kind == 'd' else None; me = None
        if s is not None: kind = 'v'; q = re.search(r'\(\s*(?:e\s*,\s*)?(\w+)\s*,', x) or re.match(r'\w+\(\s*%s\s*,\s*(\w+)' % re.escape(x), t[at:at + 300]); me = q and q[1]
        elif kind in 'nv': q = re.match(r'\w+(?:<[^()]*>)?\(\s*(?:c\s*,\s*)?([^,(){}]+),', t[at:at + 200]); me = q and q[1].strip()
        v = tree.value(s if s is not None else x, g) if x else 'the function is a value of the program'
        if not isinstance(v, set): say('no', v); continue
        n = len(w); said = []
        def fit(verdict, why='', va=0, need=''): said.append((verdict, why, va, need))
        for a in sorted(v):
            if kind in 'nv':
                o = 4 * a if kind == 'n' else a; name = 'slot %Xh' % o; own = tree.row(f, at); there = inside.get((own, o))
                if s is not None and me in ('0', 'nullptr') or me and w and w[0] == me: fit('no', 'the object is its own first word: Direct3D or FMOD, not the exe')
                elif o not in slots: fit('no', 'no table of the exe has this slot')
                elif n not in slots[o]: fit('hit', '', 0, '/'.join(map(str, sorted(slots[o]))))
                elif there and n not in there: fit('hit', '', own, '/'.join(map(str, sorted(there))))
                else: fit('ok' if there and len(there) == 1 else 'fits')
                continue
            k = taken.get(a); need = k and k[1:] if k and k[0] == '=' else k and k[2:]
            if k is None: fit('no', 'the address is no function of the exe (an import slot)' if not 0x401000 <= a < 0xCE1000 else 'the function is not in call_words.tsv: run tests/argcount/words.py', a)
            elif k == '?': fit('no', 'a jump into Windows or another library, or a function that never returns', a)
            elif need == '?': fit('no', 'plain ret, and how many words it reads cannot be told', a)
            elif need == '*' or (n >= int(need[:-1]) if need[-1] == '+' else n in map(int, need.split('|'))): fit('ok', '', a)
            elif form == 'wrapper' and overloaded(tree, f, t[at:at + 80], d): fit('no', 'another function of the same name is in sight', a)
            else: fit('hit', '', a, need)
        q = {x[0] for x in said}
        if isinstance(v, Several) and len(q) > 1: say('no', 'the name stands for several addresses')
        else: say(*min(said, key=lambda x: ('hit', 'no', 'fits', 'ok').index(x[0])))
    return out


def overloaded(tree, f, text, wrap):
    n = re.match(r'\w+', text)[0]; return any(re.search(r'\bauto\s+%s\s*=\s*\[|\b(?:inline|static|void|bool|T\*|u32|\w+[*&]?)\s+[*&]?%s\s*\([^;{}]*\)\s*(?:const\s*)?\{' % (n, n), tree.text[g]) and g not in wrap for g in tree.seen(f) if g in tree.text)


def short(f): return re.sub(r'^src/(?:x64/clean/)?', '', f)


def selftest(tree, T, wrap):
    """in place of one file: for every helper a right call, one with a word too few and one with a word too many; and the two faults this check was made for"""
    f = 'src/x64/clean/own/ai/bot_state_rocket_aim.cpp'; real = tree.text[f]; bad = []; W = '::game::exe::fn::weapons::'; A = '::game::exe::fn::ai::'; H = W + 'BSP_Rocket_SetHomingTarget'; C = '::game::exe::fn::other::memcpy'
    def look(text):
        tree.text[f] = text; tree.rows.pop(f, None); q = judge(tree, f, dict(wrap, **wrappers(tree, [f])), T); tree.text[f] = real; tree.rows.pop(f, None); return [x[2] for x in q]
    def three(what, make, n):
        if look('void t() { %s; }' % make(n))[-1:] not in (['ok'], ['fits']): bad.append(what + ': the right call is not taken as right')
        for k in (n - 1, n + 1):
            if 'hit' not in look('void t() { %s; }' % make(k)): bad.append('%s: %d words for %d not seen' % (what, k, n))
    w = lambda k: ', '.join('abcdefghijklmnopqrstuvwxyz'[i] for i in range(k)); L = lambda k: '{%s}' % w(k); more = lambda k: ', ' * (k > 0) + w(k); count = 0
    for h in sorted(BASE | set(LIST) | SECOND):
        pre = ('k3_00000000, ' if h.endswith('Via') else '') + H + ', p' * (0 if h in SECOND else LIST.get(h, 1)) + (', {{&Cpu::edi, p}}' if h in SECOND else ''); three(h, lambda k: '%s(%s, %s)' % (h, pre, L(k)), 3); count += 1
    for h, k0 in PLAIN.items(): three(h, lambda k: '%s(%s%s%s)' % (h, H, ', p' * k0, more(k)), 3); count += 1
    for h, k0 in TYPED.items(): three(h, lambda k: '%s<void, %s>(%s)' % (h, H, ', '.join(['p'] * k0 + ([w(k)] if k else []))), 3); count += 1
    o, n = next((o, n) for o in sorted(T[1]) for n in T[1][o] if 0 < n < 20 and not o & 3 and not {n - 1, n + 1} & T[1][o])      # a slot that no table has with one less or one more
    for h in ('callVirtual', 'callVirtualFloat'): three(h, lambda k: '%s(q, %d, %s)' % (h, o // 4, L(k)), n); count += 1
    three('vcall', lambda k: 'vcall<void, %d>(q%s)' % (o, more(k)), n); three('Virtual', lambda k: 'Virtual(q, %d%s)' % (o, more(k)), n); three('call of a slot', lambda k: 'call_v(e, vfn(e, q, %d), q, %s)' % (o, L(k)), n)
    v, o, n = next((v, o, min(c)) for (v, o), c in sorted(T[2].items()) if len(c) == 1 and min(c) and not o & 3 and {min(c) - 1, min(c) + 1} <= T[1].get(o, set()))      # other tables have it with one less and one more: only the exe's own function tells
    three('a virtual call against its own function', lambda k: '} void own(u32 q) { callVirtual(q, %d, %s); } Rep rows[] = {{0x%X, "", "", GAME_MEMBER(own)}}; void u() {' % (o // 4, L(k), v), n)
    three('a list and its length', lambda k: 'call_v(e, %s, p, list, %d)' % (H, k), 3); three('a cast', lambda k: 'reinterpret_cast<void (__thiscall*)(void*%s)>(%s)(p)' % (', u32' * k, H), 3)
    three('a wrapper', lambda k: '} template <class... A> void plant(void* p, A... a) { return thiscall<void, %s>(p, a...); } void u() { plant(p%s)' % (H, more(k)), 3)
    three('a wrapper with a list', lambda k: '} void plant(void* p, std::initializer_list<u32> l) { call(%s, p, l); } void u() { plant(p, %s)' % (H, L(k)), 3)
    three('any other helper', lambda k: 'plantHelper(%s, p, %s)' % (H, L(k)), 3); three('a body', lambda k: 'enter(c, %s, p, [&] { x32::call(c, %s); })' % (L(k), H), 3)
    three('plain ret', lambda k: 'call(%s, 0, %s)' % (C, L(k)), 3); three('a structure by value', lambda k: 'Vec2 z{}; thiscall<void, %s>(p, z%s)' % (H, more(k - 2)), 3); count += 12
    for one, other in (('call(%sBSP_BotApproachRocket_GetBodyAimOffset, pilot, {&aim, settings->releaseRange});' % W, 'call(%s, *reinterpret_cast<u32*>(&work) + kRocketHomingPart, {target, offset});' % H),
                       ('callFloat(%sBSP_BotTask_CommandedHeading, command, {pitch});' % A, 'call(%sBSP_Bot_SetDirectionFromHeadingPitch, controls, {heading});' % A)):
        if look('void t() { %s %s }' % (one, other)) != ['hit', 'hit']: bad.append('24.12: the fault of the rocket pilots is not seen: ' + other)
    print('selftest: %d forms with a word too few and too many, 2 old faults: %s' % (count, 'all seen' if not bad else '\n  '.join(['NOT SEEN'] + bad))); return not bad


def main():
    if '--freeze' in sys.argv: return subprocess.run([sys.executable, '-B', R + '/src/x64/tests/argcount/words.py', sys.argv[sys.argv.index('--freeze') + 1]]).returncode
    tree = Tree(); T = table(); wrap = wrappers(tree); forms = collections.defaultdict(collections.Counter); reasons = collections.defaultdict(list); used = set(); right = set(); wrong = 0
    if '--selftest' in sys.argv and not selftest(tree, T, wrap): print('CALL WORDS SELFTEST FAILED'); return 1
    for f in sorted(tree.text):
        for line, form, verdict, name, va, need, given, why in judge(tree, f, wrap, T):
            forms[form][verdict] += 1; key = (short(f), name.rstrip(')').split('::')[-1], given)
            if verdict == 'no': reasons[why].append((short(f), line, form, name))
            if verdict in ('ok', 'fits'): right.add(key[:2])
            if verdict != 'hit': continue
            if key in KNOWN: used.add(key); continue
            wrong += 1; print('%s:%d: %s: %s (%06X) takes %s stack words, given %d' % (short(f), line, form, name, va or 0, need, given))
    gone = [k for k in KNOWN if k not in used]
    for k in gone:
        if k[:2] in right: wrong += 1; print('KNOWN names a call that is right now, take the entry out: %s %s %d' % k)
    print('form                    calls   exact    fits  not judged\n' + '\n'.join('%-20s %8d%8d%8d%8d' % (k, sum(c.values()), c['ok'] + c['hit'], c['fits'], c['no']) for k, c in sorted(forms.items(), key=lambda q: -sum(q[1].values()))))
    print('not judged:\n' + '\n'.join('%8d  %s' % (len(v), k) for k, v in sorted(reasons.items(), key=lambda q: -len(q[1]))))
    if '--list' in sys.argv:
        for k, v in sorted(reasons.items()): print('---- ' + k); print('\n'.join('%s:%d %s %s' % q for q in v))
    n = sum((collections.Counter(c) for c in forms.values()), collections.Counter())
    print('CALL WORDS %s: %d files, %d calls: %d judged exactly, %d fit a table of the exe, %d not judged; %d wrong, %d known%s' % ('FAILED' if wrong else 'PASS', len(tree.text), sum(n.values()), n['ok'] + n['hit'], n['fits'], n['no'], wrong, len(used), ', %d known entries name calls this tree does not have' % (len(gone)) if gone else ''))
    return 1 if wrong else 0


if __name__ == '__main__': sys.exit(main())
