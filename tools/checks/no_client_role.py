"""no_client_role.py - check: nothing asks for a client session (role 2) any more (N1 step 5c, 22.12).
The local session (own/net/local_session.cpp) and Session_SetMode (76FAD0) have no client branch: a request for mode 2, the "join" kind
2 of the multiplayer menus (E19610) or a call of the client transport's maker (MNetworkClientXLive_Create) would leave a session in a
role nobody handles. Looks at the C++ of src/x64/clean/own (comments and the call wrappers of *_calls.h left out).
  python -B tools/checks/no_client_role.py              exit 0 = none, 1 = a request (file:line)
  python -B tools/checks/no_client_role.py --selftest   the tree passes and each planted request is found
"""
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OWN = os.path.join(ROOT, 'src', 'x64', 'clean', 'own')
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
RULES = [
    ('mode 2 asked of Session_SetMode', re.compile(r'\bSession_SetMode\s*\([^;]*?,\s*2\s*\)')),
    ('the join kind 2 set', re.compile(r'\bg_E19610\s*=\s*2\b')),
    ('the client transport made', re.compile(r'\bMNetworkClientXLive_Create\s*\(')),
]


DEFINITION = re.compile(r'^[\w:<>*&\s]+?\b\w+\s*\([^;]*\)\s*(const\s*)?\{\s*$')


def wrapper(line):
    """the call wrapper itself (a *_calls.h line) or a definition (its body comes on the next lines), not a call"""
    return line.lstrip().startswith('inline ') or bool(DEFINITION.match(line)) and not line.startswith((' ', '\t'))


def scan(root):
    found = []
    for d, dirs, files in os.walk(root):
        dirs.sort()
        for f in sorted(files):
            if not f.endswith(('.cpp', '.h', '.inc')): continue
            p = os.path.join(d, f)
            text = COMMENT.sub(lambda m: '\n' * m.group(0).count('\n'), open(p, encoding='utf-8', errors='replace').read())
            for n, line in enumerate(text.split('\n'), 1):
                if wrapper(line): continue
                for why, rule in RULES:
                    if rule.search(line): found.append('%s:%d: %s' % (os.path.relpath(p, ROOT).replace('\\', '/'), n, why))
    return found


def selftest():
    bad = []
    if scan(OWN): bad.append('the tree itself has a request')
    plants = {
        'mode 2': 'void f() { exe::Session_SetMode(&g_E188A8->field_1EF0, 2); }\n',
        'join kind': 'void f() { g_E19610 = 2; }\n',
        'client maker': 'void f(S* s) { exe::MNetworkClientXLive_Create(s, &s->t, 0, 0); }\n',
    }
    quiet = 'inline s32 MNetworkClientXLive_Create(Word a) { return 0; }\nvoid MNetworkClientXLive_Create(MNetworkClientXLive* self, Ref<Object_17>* to, u32, u32) {\n}\n// exe::Session_SetMode(x, 2);\nvoid g() { exe::Session_SetMode(x, 1); }\n'
    for name, text in plants.items():
        with tempfile.TemporaryDirectory() as d:
            open(os.path.join(d, 'plant.cpp'), 'w').write(quiet + text)
            if len(scan(d)) != 1: bad.append('plant %s: not found exactly once' % name)
    with tempfile.TemporaryDirectory() as d:
        open(os.path.join(d, 'quiet.cpp'), 'w').write(quiet)
        if scan(d): bad.append('a wrapper, a comment or mode 1 counted as a request')
    print('\n'.join(bad) or 'no_client_role selftest: ok (3 plants found, wrapper / comment / mode 1 quiet)')
    return 1 if bad else 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    f = scan(OWN)
    print('\n'.join(f) or 'no_client_role: nothing asks for a client session')
    sys.exit(1 if f else 0)
