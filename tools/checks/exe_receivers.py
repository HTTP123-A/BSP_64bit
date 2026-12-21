"""exe_receivers.py [--selftest] : our own code must give an exe member function the kind of object it works on.  exit 0 = clean.

B20.0 (usn10 / msl3, C000000D in Gun_Fire): vls_lid_nodes.h asked 71AD50 Model_FindNoteNode (exe::fn::node::find) for "vls_lid1" with a
scene node of the ship. 71AD50 takes a model holder (a {node, item} vector at +80h/+84h); a scene node has other bytes there, the exe's
checked iterator saw begin > end and raised the CRT invalid parameter. The name node::find hides that, so this check knows it.

Rule (hand-written sources of src/x64/clean/own; generated_* / lanec_* / *_calls.h copy the exe and are left out): a call of a function of
HOLDER_FUNCS whose receiver (first argument) is declared in the same file as a scene node (Node*, Ptr32<Node>, a ...Node type) or is a
scene-node link (->parent, ->firstChild, ->next, ->yawNode, ->mesh) is a problem. Find named parts of a scene node by walking it
(vls_lid.h forEachBelow / collectLids), or take the unit's model holder as the exe does ([[unit+360h]+160h]). A holder that our
types call a Node (the exe passes the same object) is accepted with `// exe_receivers: holder ...` on the call's line."""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OWN = os.path.join(ROOT, 'src', 'x64', 'clean', 'own')
# functions that take a model holder, not a scene node: how they are written in our code
HOLDER_FUNCS = [r'(?:::)?(?:game::)?exe::fn::node::find\b', r'\b0x0*71AD50u?\b', r'\bModel_FindNoteNode\b', r'\bkL3bModelFindNoteNode\b']
CALL = re.compile(r'(?:thiscall\s*<[^;()]*?(?P<t>%s)\s*>\s*\(\s*(?P<a1>[^,()]+(?:\([^()]*\))?)'
                  r'|\bcall(?:Via)?\s*(?:<[^;()]*?>)?\s*\(\s*(?:k3_\w+\s*,\s*)?(?P<c>%s)\s*,\s*(?P<a2>[^,()]+(?:\([^()]*\))?)'
                  r'|(?P<w>\bModel_FindNoteNode)\s*\(\s*(?P<a3>[^,()]+(?:\([^()]*\))?))'
                  % ('|'.join(HOLDER_FUNCS), '|'.join(HOLDER_FUNCS)))
LINK = re.compile(r'(?:->|\.)\s*(?:parent|firstChild|next|yawNode|pitchNode|mesh)\s*(?:\.get\(\)|\.address)?\s*$')
OK_MARK = 'exe_receivers: holder'                     # on the call's line: the object is the exe's model holder (as the exe passes it)
SKIP_DIR = ('generated_', 'lanec_', 'gen_src', '_retired')


def node_type(t):
    t = t.split('::')[-1]
    return t == 'Node' or t.endswith('Node') and t not in ('NoteNode',)


def declared(code, name, before):
    """the type `name` is declared with before offset `before` in code (nearest declaration), or None"""
    pat = re.compile(r'(?:\bPtr32\s*<\s*(?P<p>[\w:]+)\s*>|\b(?P<t>[A-Za-z_][\w:]*)\s*(?:const\s*)?\*)\s*(?:const\s+)?%s\b(?!\s*\()' % re.escape(name))
    last = None
    for m in pat.finditer(code, 0, before):
        last = m.group('p') or m.group('t')
    return last


def problems(rel, code):
    out = []
    for m in CALL.finditer(code):
        arg = (m.group('a1') or m.group('a2') or m.group('a3') or '').strip()
        if m.group('w') and rel.endswith('_calls.h'):
            continue                                       # the wrapper's own definition (Word self)
        why = None
        if LINK.search(arg):
            why = 'a scene-node link'
        elif re.fullmatch(r'[A-Za-z_]\w*', arg):
            t = declared(code, arg, m.start())
            if t and node_type(t):
                why = 'declared as %s' % t
        line = code.count('\n', 0, m.start()) + 1
        if why and OK_MARK in code.splitlines()[line - 1]:
            continue                                       # reviewed: the exe's own holder, only typed as a node
        if why:
            out.append('%s:%d: model-holder function 71AD50 given a scene node (%s: %s)' % (rel, line, arg, why))
    return out


def files():
    for d, ds, fs in os.walk(OWN):
        ds[:] = [x for x in ds if not x.startswith(SKIP_DIR)]
        for f in fs:
            if f.endswith(('.h', '.cpp', '.inc')) and not f.endswith('_calls.h'):
                yield os.path.join(d, f)


def scan():
    bad = []
    for p in files():
        code = open(p, encoding='utf-8', errors='replace').read()
        if '71AD50' not in code and '71ad50' not in code and 'node::find' not in code and 'FindNoteNode' not in code:
            continue
        bad += problems(os.path.relpath(p, ROOT).replace('\\', '/'), code)
    return bad


# plants: the B20.0 code (must be caught) and the right uses (must pass)
PLANTS_BAD = {
    'B20.0 vls_lid_nodes.h findLid': '''inline Node* findLid(Node* model, int number) {
    char name[16];
    std::snprintf(name, sizeof name, "vls_lid%d", number);
    return thiscall<Node*, exe::fn::node::find>(model, name);
}''',
    'scene-node link': 'Node* n = thiscall<Node*, exe::fn::node::find>(gun->yawNode, "barrel");',
    'call() with a Ptr32<Node>': 'struct S { Ptr32<Node> root; };\nvoid f(S* s) { Ptr32<Node> root = s->root; call<Node*>(::game::exe::fn::node::find, root, {"x"}); }',
    'wrapper with a node': 'void f(SceneNode* part) { Model_FindNoteNode(part, kText_barrel); }',
    'by address': 'void f(Node* m) { thiscall<Node*, 0x71AD50>(m, "a"); }',
}
PLANTS_GOOD = {
    'engines.cpp: model holder as void*': '''const auto find = [number](void* in, const char* kind) -> Node* {
        return in ? call<Node*>(::game::exe::fn::node::find, in, {name}) : nullptr; };''',
    'exe holder expression': 'auto* noteNode = exe::Model_FindNoteNode(construct2->model_160, kText_barrel);',
    'scene node to a node function': 'void f(Node* n) { call(::game::exe::fn::node::setVisibility, n, {0.0f, 0}); }',
    'reviewed holder typed as Node': 'void f(Node* model) { call(exe::fn::node::find, model, {"base"}); }   // exe_receivers: holder [[gun+360h]+160h]',
    'u32 holder': 'void f(u32 model) { call_i(e, ::game::exe::fn::node::find, model, {1}); thiscall<Node*, exe::fn::node::find>(model, "a"); }',
}


def selftest():
    ok = True
    for name, code in PLANTS_BAD.items():
        got = problems('plant.h', code)
        print('plant "%s": %s' % (name, 'caught' if got else 'NOT CAUGHT')); ok &= bool(got)
    for name, code in PLANTS_GOOD.items():
        got = problems('good.h', code)
        if got: print('right use "%s" flagged: %s' % (name, got[0])); ok = False
    return ok


def main():
    if '--selftest' in sys.argv and not selftest():
        print('exe_receivers: SELFTEST FAILED'); return 1
    bad = scan()
    for b in bad: print(b)
    print('exe_receivers: %d problem(s)' % len(bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
