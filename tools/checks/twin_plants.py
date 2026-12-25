# twin_plants.py - check: every planted fault of the twin tests still fits the text it is for, and the winner list names one owner per function.
# 1 A plant (plants_GROUP.tsv: NAME, FILE or HEADER>MODULE, OLD, NEW) whose OLD text no longer stands exactly once in its file tests nothing: run.py --plant would say so,
#   but nobody runs all of them at every change (24.12: a rename, and a line added at the end of a unit, had each switched one off). A header plant also needs
#   the module to include that header by the same path, once. OLD that begins or ends inside a word and changes it (24.12: a name became longer) is a hole, too: NEW leaves the rest of the word behind.
# 2 src/x64/k3/winners_b10.tsv: one line per address (24.12: a merge kept the lines of both sides, the old owner stood below the new one); an owner that modules.json knows has its file.
#   python -B tools/checks/twin_plants.py               exit 0 = right, 1 = a hole
#   python -B tools/checks/twin_plants.py --selftest    the real tree passes and the planted breaks fail (used by player.py)
import glob, json, os, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
CLEAN = 'src/x64/clean/'
WINNERS = 'src/x64/k3/winners_b10.tsv'

def line_ends(text): return re.sub(r"(?<!')\\n", '\n', text)              # as tests/effects_twin/run.py reads them

class Tree:
    def __init__(self, changed=None): self.changed = changed or {}
    def read(self, path):
        if path in self.changed: return self.changed[path]
        try:
            with open(os.path.join(ROOT, path), encoding='utf-8', newline='') as f: return f.read().replace('\r\n', '\n')
        except FileNotFoundError: return None
    def plants(self): return sorted(os.path.relpath(p, ROOT).replace(os.sep, '/') for p in glob.glob(os.path.join(ROOT, CLEAN, 'tests/*/plants*.tsv')))

def candidates(folder, name):
    """the places a FILE column can mean"""
    if name.startswith('src/'): return [name]                               # tests/mem_review: a file outside of clean by its whole path
    return [CLEAN + name] + [os.path.relpath(p, ROOT).replace(os.sep, '/') for p in glob.glob(os.path.join(ROOT, CLEAN, 'own/**', os.path.basename(name)), recursive=True)] if '/' not in name else [CLEAN + name]

def check(tree):
    bad, plants, rows = [], 0, 0
    for path in tree.plants():
        for number, line in enumerate(tree.read(path).split('\n'), 1):
            if not line.strip() or line.startswith('#'): continue
            where, c = '%s:%d' % (path, number), line.split('\t'); plants += 1
            if len(c) != 4: bad.append('%s: %d columns, not 4' % (where, len(c))); continue
            header, _, module = c[1].rpartition('>'); old, new = line_ends(c[2]), line_ends(c[3])
            texts = [t for t in map(tree.read, candidates(path.split('/')[-2], header or module)) if t is not None]
            if not texts: bad.append('%s: no file %s' % (where, header or module)); continue
            found = max((t.count(old) for t in texts), default=0) if len(texts) == 1 else next((t.count(old) for t in texts if old in t), 0)
            if found != 1: bad.append('%s: "%s": its text stands %d times in %s' % (where, c[0], found, header or module))
            for t in texts if found == 1 else ():                            # kFree still fits when the name became kFreeFlag, and the changed text no longer compiles
                at = t.find(old); end = at + len(old)
                cut = lambda edge: re.search(edge, old)[0] != re.search(edge, new)[0]                      # a cut word that OLD and NEW have in common stays whole
                if at >= 0 and (at and re.fullmatch(r'\w\w', t[at - 1] + old[0]) and cut(r'^\w*') or re.fullmatch(r'\w\w', old[-1] + t[end:end + 1]) and cut(r'\w*$')): bad.append('%s: "%s": its text cuts a word of %s' % (where, c[0], header or module))
            if header:
                whole = tree.read(CLEAN + module)
                if whole is None or whole.count('#include "%s"' % header) != 1: bad.append('%s: %s does not include "%s" once' % (where, module, header))
    seen = {}; modules = json.loads(tree.read(CLEAN + 'modules.json')); own = {k: v['own'] for part in [modules] + [v for v in modules.values() if isinstance(v, dict)] for k, v in part.items() if isinstance(v, dict) and 'own' in v}
    for number, line in enumerate(tree.read(WINNERS).split('\n'), 1):
        c = line.split('\t')
        if not re.fullmatch('[0-9A-Fa-f]{8}', c[0]): continue
        rows += 1; va = c[0].upper()
        if va in seen: bad.append('%s:%d: %s stands on line %d already' % (WINNERS, number, va, seen[va]))
        seen[va] = number
    for name in sorted(own):
        if tree.read(CLEAN + 'own/' + own[name]) is None: bad.append('modules.json: %s has no file own/%s' % (name, own[name]))
    return bad, plants, rows

def selftest():
    real = Tree(); wrong = ['real tree: ' + b for b in check(real)[0]]; caught = 0
    path = next(p for p in real.plants() if 'menu_twin' in p); text = real.read(path); line = next(l for l in text.split('\n') if l.count('\t') == 3 and not l.startswith('#')); c = line.split('\t')
    unit = CLEAN + c[1].rpartition('>')[2]; body = real.read(unit); winners = real.read(WINNERS); modules = real.read(CLEAN + 'modules.json'); first = next(l for l in winners.split('\n') if re.match('[0-9A-F]{8}\t', l))
    word = next(d for q in real.plants() if 'menu_twin' in q for d in (l.split('\t') for l in real.read(q).split('\n')) if len(d) == 4 and '>' not in d[1] and re.search(r'\w$', d[2]) and re.search(r'\w*$', d[2])[0] != re.search(r'\w*$', d[3])[0])
    long, named = CLEAN + word[1], line_ends(word[2])              # a plant whose OLD ends with a name that it changes
    for what, changed in (('the text was renamed', {unit: body.replace(line_ends(c[2]), '')}), ('the text stands twice', {unit: body + line_ends(c[2])}),
                          ('a name became longer', {long: real.read(long).replace(named, named + 'Longer')}),
                          ('a column is missing', {path: text.replace(line, '\t'.join(c[:3]))}), ('the unit is gone', {path: text.replace(c[1], 'own/no_such_unit.cpp')}),
                          ('a header that the unit does not include', {path: text.replace(line, '\t'.join([c[0], 'own/shared/containers.h>' + c[1].rpartition('>')[2], 'struct Array {', 'struct Array  {']))}),
                          ('two owners of one function', {WINNERS: winners + first.split('\t')[0] + '\tauto_menu\told\n'}), ('a module without its file', {CLEAN + 'modules.json': modules.replace('"own": "', '"own": "gone/', 1)})):
        if len(check(Tree(changed))[0]) > len(wrong): caught += 1
        else: wrong.append('plant not caught: ' + what)
    return wrong, caught

if __name__ == '__main__':
    if '--selftest' in sys.argv:
        wrong, caught = selftest(); print('\n'.join(wrong)); print('twin_plants selftest: %s' % ('FAILED' if wrong else 'ok (%d planted breaks caught)' % caught)); sys.exit(bool(wrong))
    bad, plants, rows = check(Tree()); print('\n'.join(bad)); print('twin_plants: %d plants, %d winner lines, %d wrong' % (plants, rows, len(bad))); sys.exit(bool(bad))
