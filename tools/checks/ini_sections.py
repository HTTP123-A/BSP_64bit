# ini_sections.py - check: every key of config/game/bsp_ultra.ini that our C++ reads lives in the section the code reads it from.
# Bug class (22.12, B20.7 integrator, fixed in 6cb6dbff3): a merge split a comment so a bare line "[damage_model] enabled=1). The smart torpedo..."
# opened a second [damage_model] section; torpedo_underkeel and the under-keel shares below it were then read outside [realism] (the defaults ran).
#   S1 a line that starts with "[" must be a whole header "[name]" (a comment after it only with ";")
#   S2 no section opened twice
#   S3 every key read in C++ as Ini*("section", "key") (src/x64: IniInt / IniFloat / IniString / IniBool and their *Of / *Or forms) that the ini
#      holds is in that section when the ini has that section (or the key lives in at most two others); else the code reads its default
#   python -B tools/checks/ini_sections.py [--selftest]      --selftest: the real file passes, then three plants must fail (the broken line of
#                                                           22.12, a section opened twice, a read key moved to another section)
import os, re, sys
from concurrent.futures import ThreadPoolExecutor
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
INI = os.path.join(R, 'config', 'game', 'bsp_ultra.ini')
SRC = os.path.join(R, 'src', 'x64')
READ = re.compile(r'\bIni(?:Int|Float|String|Bool)\w*\(\s*"([A-Za-z0-9_]+)"\s*,\s*"([A-Za-z0-9_.]+)"')
HEADER = re.compile(r'^\[([A-Za-z0-9_.]+)\]\s*(;.*)?$')


def reads():
    """{(section, key): [places]} of the literal reads in src/x64 (tests and build output left out)"""
    out = {}; paths = []
    for d, dn, fs in os.walk(SRC):
        dn[:] = [x for x in dn if x not in ('obj', 'out', 'tests', '_retired', 'gen_src')]
        paths += [os.path.join(d, f) for f in fs if f.endswith(('.cpp', '.h', '.inc', '.hpp'))]

    def text(p):
        with open(p, encoding='latin-1') as f: return f.read()
    with ThreadPoolExecutor(16) as pool:   # 9500 files; the first read of a fresh checkout waits 10 ms a file for the virus scanner: 92 s one by one
        for p, t in zip(paths, pool.map(text, paths, chunksize=32)):
            if 'Ini' not in t: continue
            for m in READ.finditer(t):
                out.setdefault((m[1].lower(), m[2].lower()), []).append('%s:%d' % (os.path.relpath(p, R).replace('\\', '/'), t.count('\n', 0, m.start()) + 1))
    return out


def faults(text, read):
    bad, section, seen, where = [], '', {}, {}
    for n, line in enumerate(text.splitlines(), 1):
        s = line.strip()
        if not s or s.startswith(';') or s.startswith('#'): continue
        if s.startswith('['):
            m = HEADER.match(s)
            if not m: bad.append('S1 line %d is not a whole section header (a broken comment?): %s' % (n, s[:90])); section = s[1:s.find(']')].lower() if ']' in s else ''; continue
            section = m[1].lower()
            if section in seen: bad.append('S2 [%s] opened again at line %d (first at line %d)' % (section, n, seen[section]))
            seen.setdefault(section, n); continue
        if '=' in s: where.setdefault(s.split('=', 1)[0].strip().lower(), set()).add(section)
    for (sec, key), places in sorted(read.items()):
        if key in where and sec not in where[key] and (sec in seen or len(where[key]) <= 2):   # a generic key (enabled) of a section the ini lacks: its default, by intent
            bad.append('S3 %s is read from [%s] (%s) but the ini has it only in [%s]' % (key, sec, places[0], '], ['.join(sorted(where[key]))))
    return bad


def main():
    text = open(INI, encoding='latin-1').read()
    read = reads()
    bad = faults(text, read) + (['S0 only %d keys found in src/x64: the source is not here (partial checkout?)' % len(read)] if len(read) < 100 else [])
    for b in bad: print('FAIL', b)
    print('ini_sections: %d sections, %d keys read by C++ (%d of them in the ini): %s' % (
        len(re.findall(r'(?m)^\[', text)), len(read), sum(1 for _, k in read if re.search(r'(?m)^%s\s*=' % re.escape(k), text, re.I)), 'FAIL' if bad else 'PASS'))
    if bad: return 1
    if '--selftest' in sys.argv:
        key = next((k for s, k in sorted(read) if s == 'realism' and re.search(r'(?m)^%s\s*=' % re.escape(k), text)), None)
        plants = {
            'broken_comment': text.replace('; [damage_model] enabled=1).', '[damage_model] enabled=1).', 1),
            'section_twice': text + '\n[realism]\n',
            'key_moved': re.sub(r'(?m)^(%s\s*=[^\r\n]*)' % re.escape(key), r'[elsewhere_plant]\n\1', text, count=1) if key else text,
        }
        missed = []
        for name, t in plants.items():
            caught = t != text and bool(faults(t, read))
            print('ini_sections: plant %-15s -> %s' % (name, 'caught' if caught else 'NOT CAUGHT')); missed += [] if caught else [name]
        if missed: print('ini_sections: FAIL plants not caught:', ' '.join(missed)); return 1
        print('ini_sections: %d plants caught' % len(plants))
    return 0


if __name__ == '__main__':
    sys.exit(main())
