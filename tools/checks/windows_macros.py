"""windows_macros.py - a name of ours that is a macro of the Windows headers (near, far, small, interface ..) compiles on Linux and fails in MSVC.

25.12: `int near = 0;` in own/ships/fire_team.h was built, flown and packed for Linux; the Windows build stopped at it. The Linux lane is the first
build of a train, so it is told here. Only headers: a .cpp is one unit and knows its includes. A file that undefines the macro itself is left alone.
  python -B tools/checks/windows_macros.py            exit 1: a declaration with such a name in src/x64/clean/own or src/shared
  python -B tools/checks/windows_macros.py --plant    a planted one has to be found
"""
import os, re, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
NAMES = r'near|far|small|hyper|interface|pascal|cdecl'
DECL = re.compile(r'\b(?:auto|bool|char|int|float|double|size_t|u8|u16|u32|u64|s8|s16|s32|s64|P3|Vec3|Vector3|[A-Z]\w*)\s*[&*]?\s+[&*]?(%s)\s*(?:=|;|\{|\[|,|\)|:(?!:))' % NAMES)
STRIP = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:[^"\\\n]|\\.)*"', re.S)
# headers that had such a name before this check, built by MSVC as they are (their units have no windows.h, or one before them undefines the name)
KNOWN = {('src/x64/clean/own/' + f, n) for f, n in (('ships/fire_team.h', 'far'), ('fx/birds.h', 'far'), ('fx/fire_fx.h', 'near'), ('shared/tree_core.h', 'far'),
         ('shared/tree_core.h', 'near'), ('weapons/shell_trails.h', 'far'), ('camera_input/input_device_manager_construct_calls.h', 'interface'))}


def faults(name, text):
    bare = STRIP.sub(lambda m: re.sub(r'[^\n]', ' ', m[0]), text); out = []
    for m in DECL.finditer(bare):
        if (name, m[1]) in KNOWN or re.search(r'#\s*undef\s+%s\b' % m[1], bare): continue
        out.append('%s:%d: "%s" is a macro of the Windows headers: choose another name' % (name, bare.count('\n', 0, m.start()) + 1, m[1]))
    return out


def main():
    if '--plant' in sys.argv:
        got = faults('plant.h', 'inline P3 f() {\n    int near = 0;\n    return a[near];\n}\n'); ok = len(got) == 1 and ':2:' in got[0] and not faults('ok.h', '// int near = 0;\nint nearest = 0;\n')
        print('windows_macros plant ' + ('caught' if ok else 'NOT CAUGHT')); return 0 if ok else 1
    bad = []; n = 0
    for top in ('src/x64/clean/own', 'src/shared'):
        for r, ds, fs in os.walk(os.path.join(REPO, top)):
            ds[:] = [d for d in ds if not d.startswith(('generated_', 'lanec_', '_retired')) and d not in ('auto', 'lua64')]
            for f in fs:
                if f.endswith(('.h', '.inl', '.inc')) and f != 'addresses.h':
                    p = os.path.join(r, f); n += 1; bad += faults(os.path.relpath(p, REPO).replace('\\', '/'), open(p, encoding='utf-8', errors='replace').read())
    print('\n'.join(bad + ['windows_macros: %d files, %d faults' % (n, len(bad))])); return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
