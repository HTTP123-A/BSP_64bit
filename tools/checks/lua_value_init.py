"""lua_value_init.py - check: a C++ type whose end calls the game's LuaObject_Destruct (B67700, fn::lua::end) starts empty.
LuaObject_Destruct reads the owner and kind of the object and, unless the kind is 0 (empty), takes the object out of its owner's slot
records. A local that no call of the game filled (an early return before readName / readIndex, a branch not taken) still gets its end:
with words left from the stack, releaseTracked works on a garbage owner and the game stops (B20.5: weapons/racks/saved_table.h
LuaValue had u32 words[5] without initializer; readTorpedoSetting returned before filling `entry` and `other` when the data has no
TorpedoSettings, and every mission stopped at its first bullet class, C0000005 in releaseTracked <- LuaObject_Destruct <- classOfId).
Rule: such a type has every data member initialized (`= {}`, `= 0`, `{}`), or a default constructor of its own that sets it
(an initializer list or a body), or no default constructor at all. A base class (`: LuaObject`) counts as a member without initializer.
  python -B tools/checks/lua_value_init.py              exit 0 = all start empty, 1 = a type that does not (file:line)
  python -B tools/checks/lua_value_init.py --selftest   the tree passes, each plant is found, the quiet forms are not
"""
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TREES = [os.path.join(ROOT, *p) for p in (('src', 'x64', 'clean', 'own'), ('src', 'game'), ('src', 'shared'), ('src', 'entry_x64'))]
SKIP = ('_retired', os.sep + 'exe' + os.sep)
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
ENDS = r'(?:lua::end\b|LuaObject_Destruct\b|0x0*B67700\b|k3_00B67700\b)'
DTOR = re.compile(r'~(\w+)\s*\(\s*\)\s*\{[^{}]*' + ENDS)
HEAD = r'\b(?:struct|class)\s+%s\b\s*(?::\s*([^{;]*))?\{'


def body_at(text, i):
    """-> the text between the brace at i and its partner"""
    depth = 0
    for j in range(i, len(text)):
        if text[j] == '{': depth += 1
        elif text[j] == '}':
            depth -= 1
            if not depth: return text[i + 1:j]
    return text[i + 1:]


def top_level(body):
    """-> the statements of the body at its own depth (a nested body or initializer is kept inside its statement and ends it)"""
    out, depth, cur = [], 0, []
    for ch in body:
        cur.append(ch)
        if ch == '{': depth += 1
        elif ch == '}':
            depth -= 1
            if depth == 0: out.append(''.join(cur).strip()); cur = []
        elif ch == ';' and depth == 0:
            out.append(''.join(cur[:-1]).strip()); cur = []
    return out


def starts_empty(name, bases, body):
    """-> '' when every default-made object is empty, else why not"""
    statements = top_level(body)
    ctor = re.compile(r'^(?:explicit\s+|constexpr\s+)*%s\s*\((.*?)\)\s*(.*)$' % name, re.S)
    default_ctor, any_ctor = None, False
    for s in statements:
        s = re.sub(r'^(?:public|private|protected)\s*:\s*', '', s)
        m = ctor.match(s)
        if not m: continue
        args, rest = m.group(1).strip(), m.group(2).strip()
        if ',' not in args and args.startswith(('const %s&' % name, '%s&&' % name, 'const %s &' % name)): continue   # copy / move
        if rest.startswith('= delete'): continue
        any_ctor = True
        if args in ('', 'void') or all('=' in a for a in args.split(',')): default_ctor = rest
    if default_ctor is None and any_ctor: return ''                        # made only by the game's calls
    if default_ctor is not None and not default_ctor.startswith('= default') and re.match(r'^(:|\{\s*[^\s}])', default_ctor): return ''
    members = []
    for s in statements:
        s = re.sub(r'^(?:public|private|protected)\s*:\s*', '', s).strip()
        if not s or '(' in s.split('=')[0].split('{')[0]: continue              # functions, constructors
        if re.match(r'^(?:using|typedef|static|constexpr|enum|friend|struct|class|union|template)\b', s): continue
        if '=' in s or re.search(r'\{.*\}\s*$', s): continue
        members.append(s)
    if bases and bases.strip(): return 'its base %s is not set by a default constructor of its own' % bases.strip()
    if members: return 'member "%s" has no initializer and no default constructor sets it' % members[0]
    return ''


def scan_text(text, where):
    text = COMMENT.sub(lambda m: '\n' * m.group(0).count('\n'), text)
    found = []
    for m in DTOR.finditer(text):
        name = m.group(1)
        heads = [h for h in re.finditer(HEAD % name, text) if h.start() < m.start()]
        if not heads: continue
        h = heads[-1]
        why = starts_empty(name, h.group(1), body_at(text, h.end() - 1))
        if why: found.append('%s:%d: %s ends with LuaObject_Destruct but does not start empty: %s' % (where, text.count('\n', 0, h.start()) + 1, name, why))
    return found


def scan(roots):
    found = []
    for root in roots:
        for d, dirs, files in os.walk(root):
            dirs.sort()
            if any(s in d + os.sep for s in SKIP): continue
            for f in sorted(files):
                if not f.endswith(('.cpp', '.h', '.inc', '.inl')): continue
                p = os.path.join(d, f)
                found += scan_text(open(p, encoding='utf-8', errors='replace').read(), os.path.relpath(p, ROOT).replace('\\', '/'))
    return found


PLANTS = {   # B20.5: the racks LuaValue as it was; the forms around it that would let the same fault through
    'words without initializer': 'struct LuaValue {\n    u32 words[5];\n    ~LuaValue() { call(exe::fn::lua::end, this); }\n};\n',
    'defaulted constructor': 'struct LuaValue {\n    u32 room[5];\n    LuaValue() = default;\n    LuaValue(const LuaValue&) = delete;\n    ~LuaValue() { call(::game::exe::fn::lua::end, room); }\n};\n',
    'base left unset': 'struct Owned : LuaObject {\n    ~Owned() { exe::LuaObject_Destruct(this); }\n};\n',
    'empty constructor body': 'struct Slot { u8 bytes[0x24]; Slot() {} ~Slot() { call(fn::lua::end, this); } };\n',
}
QUIET = '''struct A { u32 words[5] = {}; ~A() { call(exe::fn::lua::end, this); } };
struct B : LuaObject { B() : LuaObject{} {} ~B() { exe::LuaObject_Destruct(this); } };
struct C : LuaObject { C() { kind = kEmpty; } ~C() { destructIt(this); } };
class D { public: D(const D& t, const char* n) { call(exe::fn::lua::byName, &t, {this, n}); } ~D() { call(exe::fn::lua::end, this); } private: u32 w[5]; };
class E { public: E() = default; ~E() { call(exe::fn::lua::end, this); } private: u32 owner_ = 0; s32 kind_ = 0, place_ = -1; u32 x_ = 0; u8 t_{}; };
struct F { u32 w[5]; ~F() { free(this); } };
// struct G { u32 w[5]; ~G() { call(exe::fn::lua::end, this); } };
'''


def selftest():
    bad = []
    tree = scan(TREES)
    if tree: bad.append('the tree itself:\n  ' + '\n  '.join(tree))
    for name, text in PLANTS.items():
        with tempfile.TemporaryDirectory() as d:
            open(os.path.join(d, 'plant.cpp'), 'w').write(QUIET + text)
            got = scan([d])
            if len(got) != 1: bad.append('plant %s: found %d times, not once: %s' % (name, len(got), got))
    with tempfile.TemporaryDirectory() as d:
        open(os.path.join(d, 'quiet.cpp'), 'w').write(QUIET)
        got = scan([d])
        if got: bad.append('a quiet form counted: %s' % got)
    print('\n'.join(bad) or 'lua_value_init selftest: ok (%d plants found, the quiet forms quiet, the tree starts empty)' % len(PLANTS))
    return 1 if bad else 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    f = scan(TREES)
    print('\n'.join(f) or 'lua_value_init: every type ended by LuaObject_Destruct starts empty')
    sys.exit(1 if f else 0)
