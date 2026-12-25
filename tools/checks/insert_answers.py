"""insert_answers.py - an insertion into a tree of the game answers with 12 bytes (tree, node, one byte: is it new). A variable of 8 bytes for it
(a place = tree + node) lets the game write one byte past it: into another variable or into a register that the compiler saved on the stack.
25.12: addFolderOfEnding did so; on Windows the byte hit the saved pointer to the Cpu, every start wrote 4 bytes to a wrong place and 1 start of 16 stopped.
  python -B tools/checks/insert_answers.py            exit 1: a call with too small an answer in src/x64/clean/own
  python -B tools/checks/insert_answers.py --plant    the code of 25.12 has to be found
insert_answers.tsv = the addresses of these functions, from the exe."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); OWN = os.path.join(HERE, '..', '..', 'src', 'x64', 'clean', 'own')
SKIP = {'addresses.h', 'k3_direct.cpp', 'k3_direct.h', 'library_trees.cpp', 'generated.tsv'}
WORDS = r'(?:u32|uint32_t|s32|int32_t)'


def read(p): return open(p, encoding='utf-8', errors='replace').read()


def small(decl, name, text):
    """True: the declaration is known to be shorter than 9 bytes. A struct named here is looked up in the same file, then in the files it includes."""
    if re.search(r'frameWord|\.part;|isNew|\bInserted\b', decl): return False          # a place in a frame of the exe; a third field
    m = re.search(WORDS + r'\s+' + re.escape(name) + r'\s*(?:\[(\d+)\])?', decl)
    if m: return int(m[1] or 1) < 3
    t = re.match(r'\s*(?:const )?([\w:]+)', decl); t = t[1].split('::')[-1] if t else ''
    for src in text:
        s = re.search(r'struct ' + re.escape(t) + r'\s*\{([^}]*)\}', src)
        if s:
            fields = re.sub(r'//[^\n]*', '', s[1]); n = sum(f.count(',') + 1 for f in fields.split(';') if f.strip() and '(' not in f)
            return n < 3 and not re.search(r'\bString\b|field_[89A-F]|\[', fields)
    return False


def faults(files):
    ids = {int(l, 16) for l in read(os.path.join(HERE, 'insert_answers.tsv')).split('\n') if l and l[0] != '#'}
    names = {m[1] for m in re.finditer(r'constexpr uint32_t (\w+) = 0x([0-9A-F]+);', read(os.path.join(OWN, 'exe', 'addresses.h'))) if int(m[2], 16) in ids}
    use = re.compile(r'::(' + '|'.join(map(re.escape, sorted(names))) + r')\b[^;{]*?(?:\{|\()?[^;{&]*?\{?&(\w+), ?&?\w+')
    bad, seen = [], 0
    for p, t in files.items():
        for m in use.finditer(t):
            before = t[:m.start()]; v = m[2]
            if 'EXE_ROW' in before[before.rfind('\n'):]: continue
            args = re.search(r'\{&(\w+), ?&?(\w+)\}', t[m.start():m.start() + 400]) or re.search(r', &(\w+), &(\w+)\)', t[m.start():m.start() + 400])
            if not args: continue
            v = args[1]; seen += 1
            d = [x for x in re.finditer(r'(?m)^[^\n]*?[\w>\]}&] ' + re.escape(v) + r'\s*(?:\[\d+\])?\s*(?:[;,={(])[^\n]*', before) if 'return' not in x[0]]
            d += [x for x in re.finditer(r'(\w+) ' + re.escape(v) + r';', t[before.rfind('\n'):m.end()])]
            if d and small(d[-1][0].strip(), v, [t] + [files[k] for h in re.findall(r'#include "([^"]+)"', t) for k in files if k.replace('\\', '/').endswith('/' + h.split('../')[-1])]): bad.append('%s:%d: %s answers 12 bytes, %s has less: %s' % (os.path.relpath(p, OWN).replace('\\', '/'), before.count('\n') + 1, m[1], v, d[-1][0].strip()[:100]))
    return bad, seen


def sources():
    return {os.path.join(r, x): read(os.path.join(r, x)) for r, _, fs in os.walk(OWN) for x in fs if x.endswith(('.cpp', '.h')) and x not in SKIP}


if __name__ == '__main__':
    files = sources()
    if '--plant' in sys.argv:
        p = next(k for k in files if k.endswith('search_names.cpp')); was = files[p]; files[p] = was.replace('{&added, &copy}', '{&there, &copy}')
        bad, _ = faults(files); ok = files[p] != was and any('search_names' in b for b in bad)
        print('insert_answers plant ' + ('caught' if ok else 'NOT CAUGHT')); sys.exit(0 if ok else 1)
    bad, seen = faults(files); print('\n'.join(bad + ['insert_answers: %d calls, %d faults' % (seen, len(bad))])); sys.exit(1 if bad or not seen else 0)
