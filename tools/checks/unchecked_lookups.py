# unchecked_lookups.py - check (memreview, 24.12): the three mistakes the review of our C++ met again and again, each many more than three times.
#   L  the answer of a lookup by a number or a name from game data is used before anybody has looked whether there is one: a key a scene group does not have
#      (ScenePropertyBag_Find), a class number or Type nobody knows (VehicleClass_GetOrCreate, BulletClass_AcquireAndFinalise, DeviceClass_ResolveFromLua), an
#      entity or power-up name, the unit of a script command that has died (call.object). The game then reads near address 0. Repairs: scene::orZero, script::gone, if.
#   N  a number of a script (LuaObject_GetInteger, call.integer) is the place in a list before it was compared with anything. Repairs: call.place, script::noPlayer, clamp.
#   T  sprintf / strcpy into a "char name[N]" that the longest result does not fit: %d needs 11 letters and the 0, %s has no end. Repair: a longer block, snprintf.
# How it reads: function by function, from the answer on to the first line that uses it; a test, a comparison or a repair above makes the answer known. An answer
# that is only handed on to another function is not followed, so a clean run is no proof. Wrong only when the data cannot be so (most keys of an entity stand in its
# template, class numbers of a list were made from classes): such places of today ("OPEN" = a real one, rare, reported by memreview 24.12) are in unchecked_lookups_baseline.tsv (file, function, rule:call, how many, why).
# The list only gets shorter: one more in a function than there = FAIL. Fewer = a note, and --update writes the smaller number (it never adds a line).
#   python -B tools/checks/unchecked_lookups.py [--list | --update]     exit 0 = nothing new, 1 = a new one
#   python -B tools/checks/unchecked_lookups.py --selftest              the real tree passes and the planted faults fail (used by player.py)
import collections, os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
BASE = 'tools/checks/unchecked_lookups_baseline.tsv'
FOLDERS = ('src/x64/clean/own', 'src/game', 'src/shared')
EXTS = ('.cpp', '.h', '.inc', '.inl', '.hpp')
FIND = (r'ScenePropertyBag_Find(?:ByCString_[AB])?|VehicleClass_GetOrCreate(?:Thunk)?|BulletClass_AcquireAndFinalise|DeviceClass_Resolve(?:FromLua|AndActivate)|'
        r'EntityRegistry_FindEntityByName|PowerUpManager_FindClassByName|SoundManager_FindClassByName')
ROWS = r'scenePropertyBag::find|unitClass::byNumber|shot::classOf|deviceClass::resolve\w*|kVehGetOrCreate|VehGetOrCreate|l3d_kVehicleClassGetOrCreate|kBagFind|l3d2_kBagFind'
LOOK = re.compile(r'\bexe::(%s)\s*\(|\b(?:call\w*|e\.call|m\.callr|enter)\s*(?:<[^;()]*?>)?\s*\([^;()]*?\b(%s)\b|\b(call\.object)\s*(?:<\w+>)?\s*\(' % (FIND, ROWS))
NUMBER = re.compile(r'\bexe::(LuaObject_GetInteger)\s*\(|\b(call\.integer)\s*\(')
COPY = re.compile(r'\b(?:exe::|std::)?(sprintf|strcpy|strcat)\s*\(\s*(\w+)\s*,\s*([^;]*)\)\s*;')
FORMAT = {'d': 11, 'i': 11, 'u': 10, 'x': 8, 'X': 8, 'c': 1}

def plain(text):
    """C++ without comments (as long as before: places stay), texts kept"""
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', lambda m: m[0] if m[0][0] in '"\'' else re.sub(r'[^\n]', ' ', m[0]), text, flags=re.S)
def closing(text, i):
    """the place behind the bracket that closes the one at i"""
    depth = 0
    for j in range(i, min(len(text), i + 3000)):
        depth += (text[j] == '(') - (text[j] == ')')
        if depth == 0: return j + 1
    return i + 1
NOT_HEAD = 'if|for|while|switch|catch|else|return|do|case|namespace|extern|struct|class|enum|union|template|using|typedef|static_assert|constexpr auto'
HEAD = re.compile(r'(?m)^ {0,4}(?!(?:%s)\b)[A-Za-z_][^;={}()\n]*?(?<![~\w])([~\w]+)\s*\([^;{}]*\)[^;{}()=]*\{' % NOT_HEAD)
def functions(text):
    """(name, start of the body, start of the next one)"""
    heads = [(m.start(), m.end(), m[1]) for m in HEAD.finditer(text)]
    for i, (_, body, name) in enumerate(heads): yield name, body, heads[i + 1][0] if i + 1 < len(heads) else len(text)

def first_use(name, text, used, tested):
    """the first thing that happens to `name` in text: used wrongly (True) or known / gone (False)"""
    v = re.escape(name)
    for line in re.finditer(r'[^;{}]*[;{}]', text):
        s = line[0]
        if not re.search(r'\b%s\b' % v, s): continue
        if re.search(tested.replace('@', v), s): return False
        if re.search(used.replace('@', v), s): return True
        if re.search(r'(?<![\w.>])%s\s*=(?!=)' % v, s): return False          # another value now
    return False
POINTER_USED = r'(?<![\w.>&])@\s*->|\*\s*@\b(?!\s*[*,)])|\b(?:at|memory|callVirtual)<[^;()]*?>\(\s*(?:pointer<[^;()]*?>\()?@\b|\b(?:pointer|as)<[^;()]*?>\(@\)\s*->|\b(?:callVirtual)\(@\b|\b[em]\.(?:r8|r16|r32|w8|w16|w32|f32|u8|u16|u32)\(\s*@\b|\bvfn\(e, @\b'
POINTER_TESTED = r'!\s*@\b(?!->)|\b(?:gone|orZero|if|while|assert|CHECK)\s*\([^;]*?(?<![\w.>])@\s*(?:[)&|?]|[!=]=)|(?<![\w.>])@\s*(?:&&|\|\||\?|[!=]=)|\b(?:gone|orZero)\([^;]*@\b|&&\s*@\s*[)&]'
NUMBER_USED = r'\[\s*(?:u32\(|s32\(|size_t\()?@\)?\s*(?:[-+]\s*\w+\s*)?\]|\b(?:4|8|12|16)u? \* (?:u32\()?@\b|\b@ \* (?:4|8|12|16)\b'
NUMBER_TESTED = r'(?<![\w.>])@\s*(?:[<>]|[!=]=)|(?:[^-<]>=?|[^<]<=?|[!=]=)\s*(?:u32\(|s32\()?@\b|\b(?:clamp|min|max|noPlayer|numberWithin|gone|switch)\b[^;]*@\b'

def longest(fmt, args):
    """letters of the longest result with its 0; None = no end"""
    n = 1
    for piece in re.finditer(r'%([-0 +#]*)(\d*)(?:\.(\d+))?[hl]*([a-zA-Z%])|\\.|.', fmt, re.S):
        if piece[4] is None: n += 1; continue
        if piece[4] == '%': n += 1; continue
        if piece[4] == 's':
            if not piece[3]: return None
            n += int(piece[3]); continue
        if piece[4] not in FORMAT: return 0                                 # %f and the like: not judged
        n += max(FORMAT[piece[4]], int(piece[2] or 0))
    return n

def text_of(path, name):
    """kText_x of the generated code: NAME_calls.h says behind it which text it is"""
    calls = R + '/' + re.sub(r'_\d+(_p\d+)?\.cpp$', '', path) + '_calls.h'
    if not os.path.isfile(calls): return None
    m = re.search(r'\b%s = [^;]*;\s*// "(.*)"\s*$' % re.escape(name), open(calls, encoding='utf-8', errors='replace').read(), re.M)
    return m and m[1]
def scan(path, raw):
    """[(function, rule:call, line)]"""
    text = plain(raw); out = []
    if not (LOOK.search(text) or NUMBER.search(text) or COPY.search(text)): return out
    for fn, a, b in functions(text):
        body = text[a:b]
        for what, rx, used, tested in (('L', LOOK, POINTER_USED, POINTER_TESTED), ('N', NUMBER, NUMBER_USED, NUMBER_TESTED)):
            for m in rx.finditer(body):
                call = next(g for g in m.groups() if g); end = closing(body, body.index('(', m.start())); start = max(body.rfind(c, 0, m.start()) for c in ';{}') + 1
                before, after = body[start:m.start()], body[end:]; hit = False; key = body[m.start():end - 1].rsplit(',', 1)[-1].strip()
                if body[m.start():m.start() + 5] == 'enter':
                    keys = re.findall(r'\bword\w+ = (game::exe::[\w:]+);', body[max(0, start - 160):start]); key = keys[-1] if keys else '?'
                    if body.count(key + ';', max(0, start - 900), start) > 1: continue
                if what == 'L' and re.search(r'\bif\s*\([^;{}]*(?:Find|Contains)\w*\([^;{}]*%s' % re.escape(key), body[:start]): continue   # the same key was asked for before
                if what == 'L' and re.match(r'\s*->', after) : hit = True    # exe::Find(...)->field
                elif what == 'L' and re.search(r'\b(?:r8|r16|r32|vfn)\(\s*(?:e,\s*)?$', before) and re.match(r'\s*\+', after): hit = True
                elif what == 'L' and body[m.start():m.start() + 5] == 'enter':   # the code of the exe in registers: the answer is in eax
                    rest = after[after.find(';') + 1:]; moved = re.match(r'\s*(e[bcds][xip]|ebp) = eax;', rest)
                    if moved: rest = rest[moved.end():]
                    hit = first_use(moved[1] if moved else 'eax', rest[:600], POINTER_USED, POINTER_TESTED + r'|result = (?:u32\()?@\b')
                elif what == 'N' and re.search(r'\[\s*$', before): hit = True
                else:
                    to = re.search(r'(?:^|[\s*&(])(\w+)\s*=\s*(?:[us]32\(|addressOf\(|pointer<\w+>\()?$', before) or re.search(r'[\s*&](\w+)\s*=\s*[^=;?]*$', before)
                    if to and not re.search(r'\b(?:orZero|gone|clamp|min|max|numberWithin)\s*\(', before) and not re.search(r'\bif\s*\(\s*(?:const\s+)?[\w:<>*\s]+=', before):
                        rest = after[after.find(';') + 1:] if ';' in after[:400] else after; hit = first_use(to[1], rest, used, tested)
                if hit: out.append((fn, what + ':' + call, text.count('\n', 0, a + m.start()) + 1))
        for m in COPY.finditer(body):
            room = re.findall(r'\bchar\s+%s\s*\[\s*(\d+)\s*\]' % re.escape(m[2]), body[:m.start()])
            if not room: continue
            what = m[3].split(',')[0].strip(); fmt = what[1:-1] if what[:1] == '"' else text_of(path, what)
            if m[1] == 'sprintf': need = 0 if fmt is None else longest(fmt, m[3])
            else: need = len(what) - 1 if what[:1] == '"' else None
            if need is None or need > int(room[-1]): out.append((fn, 'T:' + m[1], text.count('\n', 0, a + m.start()) + 1))
    return out

class Tree:
    """the product's sources; `over` = {path: text} for the planted faults"""
    kept = {}
    def __init__(self, over=None): self.over = over or {}
    def names(self):
        for top in FOLDERS:
            for d, dirs, files in os.walk(R + '/' + top):
                dirs[:] = sorted(x for x in dirs if x not in ('tests', 'obj', 'lift', 'exe', 'lua64', '_retired'))
                for f in sorted(files):
                    if f.endswith(EXTS) and not f.endswith(('_calls.h', '_types.h')): yield os.path.relpath(d, R).replace('\\', '/') + '/' + f
    def found(self):
        for p in [*self.names(), *(x for x in self.over if not os.path.exists(R + '/' + x))]:
            if p in self.over: yield p, scan(p, self.over[p]); continue
            if p not in self.kept: self.kept[p] = scan(p, open(R + '/' + p, encoding='utf-8', errors='replace').read())
            yield p, self.kept[p]

def baseline():
    rows = {}
    if os.path.exists(R + '/' + BASE):
        for l in open(R + '/' + BASE, encoding='utf-8'):
            f = l.rstrip('\r\n').split('\t')
            if len(f) >= 4 and not l.startswith('#'): rows[tuple(f[:3])] = (int(f[3]), f[4] if len(f) > 4 else '')
    return rows
def compare(tree, known):
    """(new ones as lines, {key: how many there are now})"""
    now = collections.defaultdict(list)
    for p, hits in tree.found():
        for fn, call, line in hits: now[(p, fn, call)].append(line)
    new = ['%s:%s %s: %s, %d here, %d known' % (p, ','.join(map(str, l)), fn, call, len(l), known.get((p, fn, call), (0,))[0]) for (p, fn, call), l in sorted(now.items()) if len(l) > known.get((p, fn, call), (0,))[0]]
    return new, {k: len(v) for k, v in now.items()}
def write(rows):
    with open(R + '/' + BASE, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# unchecked_lookups.py: places of 24.12 that it cannot tell from a fault. Only gets shorter. file, function, rule:call, how many, why it is none (or where it is written down)\n')
        for k, (n, why) in sorted(rows.items()): f.write('\t'.join([*k, str(n), why]) + '\n')

def main():
    known = baseline(); new, now = compare(Tree(), known)
    if '--list' in sys.argv:
        for p, hits in Tree().found():
            for fn, call, line in hits: print('%s:%d\t%s\t%s' % (p, line, fn, call))
        return 0
    fewer = {k: now.get(k, 0) for k, (n, _) in known.items() if now.get(k, 0) < n}
    if '--update' in sys.argv: write({k: (now[k] if k in fewer else n, why) for k, (n, why) in known.items() if now.get(k, 0)}); fewer = {}
    for l in new: print('unchecked_lookups: NEW ' + l)
    if new: print('look whether there is one before you use it (scene::orZero, script::gone, an if), or compare the number first; what the three rules mean: the head of this file')
    if fewer: print('unchecked_lookups: %d lines of the baseline are too high now, --update writes them down: %s' % (len(fewer), ', '.join('%s %s' % (k[0].rsplit('/', 1)[-1], k[1]) for k in list(fewer)[:4])))
    print('unchecked_lookups: %s (%d known places in %d functions)' % ('FAILED, %d new' % len(new) if new else 'PASS', sum(n for n, _ in known.values()), len(known)))
    return 1 if new else 0

def selftest():
    OWN = 'src/x64/clean/own/'; bad = 0; known = baseline(); read = lambda p: open(R + '/' + p, encoding='utf-8').read()
    def plant(what, over, wanted):
        nonlocal bad
        new, _ = compare(Tree(over), known); ok = len(new) == 1 and wanted in new[0]; bad += not ok
        print('  %s: %s' % (what, 'caught' if ok else 'MISSED %s' % new[:2]))
    def without(path, good, planted):
        t = read(path); assert t.count(good) >= 1, '%s: the text of the plant is gone: %s' % (path, good); return {path: t.replace(good, planted, 1)}
    if main(): return 1
    s = OWN + 'generated_shared_units/xunits733b10e_01.cpp'
    plant('the guard of "Columns" taken away', without(s, '::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Columns), "Columns")', 'exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Columns)'), 'L:ScenePropertyBag_Find')
    s = OWN + 'generated_shared_scene/xscene412010e_01.cpp'
    plant('the guard of a water mine taken away', without(s, 'if (!find || !find2) {', 'if (false) {'), 'L:ScenePropertyBag_Find')
    plant('the number of a text back to 8 letters', without(OWN + 'generated_effects/h4aed50_01.cpp', 'char number[12]{};', 'char number[8]{};'), 'T:sprintf')
    new = lambda body: {OWN + 'script/planted.cpp': '#include "own/hot.h"\nnamespace script {\n' + body + '\n}\n'}
    plant('a class that is used at once', new('void a(s32 n) {\n    exe::VehicleClass_GetOrCreate(n, 1, 0)->prepare();\n}'), 'L:VehicleClass_GetOrCreate')
    plant('a dead unit in a script command', new('Count b(Call call) {\n    Unit* const unit = call.object(0);\n    unit->level = 1;\n    return 0;\n}'), 'L:call.object')
    plant('the answer in a register', new('void c(Cpu& c) {\n    enter(c, esp, game::exe::fn::unitClass::byNumber, 0x1);\n    ecx = memory<u32>(eax + 0x70);\n}'), 'L:unitClass::byNumber')
    plant("a script's number as a place", new('void d(LuaObject* o) {\n    const s32 i = exe::LuaObject_GetInteger(o);\n    list[i] = 1;\n}'), 'N:LuaObject_GetInteger')
    plant('a name copied into 32 letters', new('void f(const char* name) {\n    char text[32];\n    strcpy(text, name);\n}'), 'T:strcpy')
    good = new('Count b(Call call) {\n    Unit* const unit = call.object(0);\n    if (gone(unit, "b")) return 0;\n    unit->level = 1;\n    const s32 i = call.integer(1);\n    if (i < 0 || i >= 8) return 0;\n    list[i] = 1;\n    char text[12];\n    sprintf(text, "%d", i);\n    return 0;\n}')
    left, _ = compare(Tree(good), known); bad += bool(left); print('  the same with their tests: %s' % ('passes' if not left else 'REPORTED %s' % left[:2]))
    print('unchecked_lookups selftest: %s' % ('FAILED' if bad else 'PASS (8 plants)')); return 1 if bad else 0

if __name__ == '__main__': sys.exit(selftest() if '--selftest' in sys.argv else main())
