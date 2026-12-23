"""shot_class_finish.py - check: our hand-written C++ takes a shot class (Bullets[id]) only finished, through 6EAFE0
BulletClass_AcquireAndFinalise (exe::fn::shot::classOf, launch.cpp keepFinished), never through the bare loader 6EA910 (classOfId,
BulletClass_GetOrCreate). The bare loader leaves the class's look unresolved: slot 5 (resolveEffect) loads the Mesh named at +A0h into +A8h
and sets +C8h. A bomb or torpedo of an unfinished class reads [[cls + A8h] + 0Ch] in BombProjectile_Activate and the game stops
(B20.8: readTorpedoSetting kept the long setting 11xx with classOfId; the AI submarine's first long shot in USNAS, C0000005 at 0000000C
<- BombProjectile_Activate <- TorpedoProjectile_Activate). In game the same fault is told by launch.cpp tellUnfinished
("BSPCHECK shot class unfinished", the flight judge hidden_run.ps1 UNFINISHED_SHOT).
Translated game code (generated_*, lanec_*, auto, exe, k3 tables) keeps the game's own calls and is not looked at.
  python -B tools/checks/shot_class_finish.py              exit 0 = clean, 1 = a bare class load (file:line)
  python -B tools/checks/shot_class_finish.py --selftest   the tree passes, each plant is found, the quiet forms are not
"""
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TREES = [os.path.join(ROOT, 'src', 'x64', 'clean', 'own')]
SKIP_DIRS = re.compile(r'^(?:generated_\w*|lanec_\w*|auto|exe|_retired)$')
SKIP_FILES = re.compile(r'^k3_direct\.(?:cpp|h)$|_calls\.h$|_types\.h$')
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
STRING = re.compile(r'"(?:\\.|[^"\\])*"')
BARE = r'(?:BSP_BulletClass_GetOrCreate|BulletClass_GetOrCreate|k3a?_006EA910|0x0*6EA910u?)'
RULES = [
    ('classOfId called', re.compile(r'\bclassOfId\s*\(\s*(?!CountedClass\b)(?=[^)\s])')),
    ('bare loader called', re.compile(r'\b(?:call\w*|enter)\s*(?:<[^<>()]*>)?\s*\((?:\s*c\s*,[^,]*,)?\s*(?:[\w:]*::)?' + BARE + r'\b')),
    ('bare loader called', re.compile(r'\bexe::BulletClass_GetOrCreate\s*\(')),
]


def scan_text(text, name):
    text = STRING.sub('""', COMMENT.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text))
    found = []
    for why, rule in RULES:
        for m in rule.finditer(text):
            line = text.count('\n', 0, m.start()) + 1
            found.append('%s:%d: %s: take the class with exe::fn::shot::classOf (launch.cpp keepFinished), it resolves its look' % (name, line, why))
    return sorted(set(found))


def scan(trees):
    found = []
    for tree in trees:
        for d, dirs, files in os.walk(tree):
            dirs[:] = [x for x in dirs if not SKIP_DIRS.match(x)]
            for f in files:
                if not f.endswith(('.cpp', '.h', '.inc')) or SKIP_FILES.search(f): continue
                p = os.path.join(d, f)
                found += scan_text(open(p, encoding='utf-8', errors='replace').read(), os.path.relpath(p, ROOT).replace('\\', '/'))
    return found


PLANTS = {   # B20.8: readTorpedoSetting as it was; the other bare ways to the same unfinished class
    'classOfId kept': 'void readTorpedoSetting(s32 id, CountedObject* fast) {\n    CountedClass kept;\n    classOfId(&kept, slowId);  // its user stays ours\n}\n',
    'callRegisters GetOrCreate': 'void f() { CountedClass held; callRegisters(exe::fn::weapons::BSP_BulletClass_GetOrCreate, &held, id); }\n',
    'call by address': 'void g() { call<u32>(0x6EA910, &held, {id}); }\n',
    'translated wrapper': 'void h() { exe::BulletClass_GetOrCreate(&handle, id); }\n',
}
QUIET = '''CountedClass* classOfId(CountedClass* out, s32 id);
CountedClass* classOfId(CountedClass* out, s32 id) { return out; }
CountedObject* keepFinished(s32 id) { CountedClass kept; callRegisters(exe::fn::shot::classOf, &kept, id); return kept.get(); }
x32::Rep rows[] = { {0x6EA910, "weapon_launch", "classOfId", GAME_REGISTERS(classOfId)} };
extern "C" const x32::Fn k3a_006EA910 = GAME_REGISTERS(classOfId); extern "C" void k3_006EA910(x32::Cpu& c) { k3a_006EA910(c); }
// classOfId(&kept, slowId) was the B20.8 fault
const char* why = "classOfId(&kept, id) leaves +A8h empty";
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
    print('\n'.join(bad) or 'shot_class_finish selftest: ok (%d plants found, the quiet forms quiet, the tree takes classes finished)' % len(PLANTS))
    return 1 if bad else 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    f = scan(TREES)
    print('\n'.join(f) or 'shot_class_finish: every shot class our C++ keeps is taken finished (6EAFE0)')
    sys.exit(1 if f else 0)
