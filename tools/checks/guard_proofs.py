# guard_proofs.py - check: every recorded deliberate difference from the exe that protects the game (kinds below) is still in the code.
# Why (20/12, two crashes of USN05): commit 3ae1f3254 ("rows follow the exe") took out the null test of 8685E0 although changes/effects_clean.tsv recorded it.
# The judge cannot see that: it rewards being equal to the exe, and where the exe faults the case is left out.
# Each row of src/x64/clean/changes/*.tsv of these kinds carries its proof in the 8th column:
#     FILE#FUNCTION#CODE            several proofs: " ;; " between them, all must hold
#   FILE      below src/x64/clean/own, or from the repo root when it starts with src/
#   FUNCTION  a function of that file (the last part of its name); the code must stand inside its body. * = anywhere in the file
#   CODE      a piece of the code, compared without comments and white space
# A row fails when: it has no proof (unless it is in guard_proofs_open.txt, a list that only shrinks) | the code is not there | the body that holds the proof
# is switched off in config/game/replace.ini (then the guard would stand in a body that never runs) | MOD_CHANGES.tsv is not what port.py changes writes |
# a difference of any kind stands there twice (a merge that kept the old and the new row, 24.12: gun_flash with two proofs, one of them gone from the code).
# A guard that is taken out on purpose: change the row to the kind "exe" and say "Dropped on purpose: WHY" in it. Such a row needs no proof.
#   python -B tools/checks/guard_proofs.py              exit 0 = all there, 1 = a hole
#   python -B tools/checks/guard_proofs.py --selftest   the real tree passes and the planted breaks fail (used by player.py)
import glob, os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
OWN, CHANGES, MOD, INI = 'src/x64/clean/own/', 'src/x64/clean/changes/', 'src/x64/clean/MOD_CHANGES.tsv', 'config/game/replace.ini'
OPEN = 'tools/checks/guard_proofs_open.txt'
OPEN_MOST = 0                                                               # the list may only get shorter: lower this number with it
GUARDS = {'safe', 'fix', 'bugfix', 'safety', 'limit'}
KINDS = GUARDS | {'exe', 'feature', 'speed', 'faster', 'removal', 'simplification'}
HEAD = 'va\tmodule\tkind\tdifference\tsource\tswitch\tstate\tproof\tjudge'   # judge (9th, may be left out): the first differences of the judge the line covers (weigh.py)

def code(text):
    """C++ text without comments, strings kept"""
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', lambda m: m[0] if m[0][0] in '"\'' else ' ', text, flags=re.S)
def tight(text): return re.sub(r'\s+', '', text)
def bodies(text, name):
    """the bodies of all functions of that name in text (comments gone)"""
    out = []; plain = re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', lambda m: re.sub(r'[{}()]', ' ', m[0]), text)   # brackets inside texts ("}") count for nothing
    for m in re.finditer(r'(?<![\w.>])' + re.escape(name) + r'\s*\(', text):
        line = re.sub(r'__declspec\(\w+\)', '', text[text.rfind('\n', 0, m.start()) + 1:m.start()])
        if re.search(r'[;=(]|\breturn\b', line.split('{')[-1]): continue       # a call, not a definition
        depth = 0
        for i in range(m.end() - 1, len(text)):
            depth += (plain[i] == '(') - (plain[i] == ')')
            if depth == 0: break
        head = re.match(r'\s*(?:const\b\s*)?(?:noexcept\b\s*)?(?:->\s*[\w:<>*& ]+)?\{', text[i + 1:i + 200])
        if not head: continue
        start = i + head.end(); depth = 0
        for j in range(start, len(text)):
            depth += (plain[j] == '{') - (plain[j] == '}')
            if depth == 0: out.append(text[start:j + 1]); break
    return out

class Tree:
    """the files of the repository; `over` = {path: text} for the planted breaks"""
    kept = {}
    def __init__(self, over=None): self.over = over or {}
    def read(self, path):
        if path in self.over: return self.over[path]
        if path not in self.kept: self.kept[path] = open(R + '/' + path, encoding='utf-8', errors='replace').read() if os.path.isfile(R + '/' + path) else None
        return self.kept[path]
    def names(self): return sorted(CHANGES + os.path.basename(p) for p in glob.glob(R + '/' + CHANGES + '*.tsv'))

def rows_of(tree):
    return [(f, n, l.split('\t')) for f in tree.names() for n, l in enumerate(tree.read(f).split('\n'), 1) if l.strip()]
def key_of(f): return '\t'.join(f[:4])
def switches(text):
    out = {}
    for l in (text or '').split('\n'):
        l = l.split(';')[0].strip()
        if '=' in l: k, v = l.split('=', 1); out[k.strip()] = v.strip()
    return out
def names_of(tree):
    out = {}
    for l in (tree.read('src/game/exe/exe.tsv') or '').split('\n'):
        f = l.split('\t')
        if len(f) > 2 and f[0] == 'fn': out.setdefault(int(f[1], 16), []).append(f[2])
    return out

def switched_off(text, va, ini, names, module=None):
    """the module of the row of this address in this file when the play ini takes another body"""
    modules = set(re.findall(r'\{\s*0[xX]0*%X\s*,\s*"([^"]+)"' % va, text))
    for n in names.get(va, []): modules |= set(re.findall(r'\bfn::%s\s*\)\s*,\s*"([^"]+)"' % re.escape(n), text))
    if not modules and module: modules = {module}                              # a script row (ROW(0x8BFD50, "GetInputOn", ...)) or a header names no module: the one of the change row
    off = sorted(m for m in modules if ini.get('%08X:%s' % (va, m), ini.get('%08X' % va, ini.get(m))) == '0')
    return off[0] if modules and len(off) == len(modules) else None

def prove(tree, va, proof, ini, names, module=None):
    """None, or what is wrong"""
    for part in proof.split(' ;; '):
        f = part.split('#', 2)
        if len(f) != 3 or not all(x.strip() for x in f): return 'the proof is not FILE#FUNCTION#CODE: %s' % part
        path, function, want = f[0].strip(), f[1].strip(), tight(f[2])
        if len(want) < 10: return 'the code of the proof says too little: %s' % f[2]
        path = path if path.startswith('src/') else OWN + path
        text = tree.read(path)
        if text is None: return 'no file %s' % path
        text = code(text)
        places = [text] if function == '*' else bodies(text, function)
        if not places: return 'no function %s in %s' % (function, path)
        if not any(want in tight(b) for b in places): return '%s of %s has lost: %s' % ('the code' if function == '*' else function, path, f[2].strip())
        off = switched_off(text, va, ini, names, module)
        if off: return 'the body in %s (module %s) is switched off in %s: the guard does not run' % (path, off, INI)
    return None

def check(tree):
    bad = []; rows = rows_of(tree); ini = switches(tree.read(INI)); names = names_of(tree)
    opened = [l for l in (tree.read(OPEN) or '').split('\n') if l.strip() and not l.startswith('#')]; used = set(); proved = 0; seen = {}
    if len(opened) > OPEN_MOST: bad.append('%s has %d rows, at most %d are allowed: give the new row a proof' % (OPEN, len(opened), OPEN_MOST))
    for path, n, f in rows:
        where = '%s:%d %s %s' % (os.path.basename(path), n, f[0], f[1] if len(f) > 1 else '')
        if len(f) not in (8, 9): bad.append('%s: %d columns, not 8 or 9 (%s)' % (where, len(f), HEAD.replace('\t', ' '))); continue
        if f[2] not in KINDS: bad.append('%s: unknown kind "%s"' % (where, f[2])); continue
        first = seen.setdefault('\t'.join(f[:6]), where)
        if first != where: bad.append('%s: the difference stands twice, the other row is %s' % (where, first))
        if f[2] == 'exe' and 'Dropped on purpose: ' not in f[3]: bad.append('%s: kind exe without "Dropped on purpose: WHY"' % where)
        if f[2] not in GUARDS: continue
        if not f[7].strip():
            if key_of(f) in opened: used.add(key_of(f))
            else: bad.append('%s: no proof in the 8th column: %s' % (where, f[3][:100]))
            continue
        wrong = prove(tree, int(f[0], 16), f[7], ini, names, f[1])
        if wrong: bad.append('%s: %s' % (where, wrong))
        else: proved += 1
    for l in opened:
        if l not in used: bad.append('%s: the row is gone or has its proof now, take it out and lower OPEN_MOST: %s' % (OPEN, l[:80]))
    want = HEAD + '\n' + '\n'.join(sorted({'\t'.join(f) for _, _, f in rows})) + '\n'
    if tree.read(MOD) != want: bad.append('%s is not up to date: python -B src/x64/clean/port.py changes' % MOD)
    return bad, proved, len(opened)

def selftest():
    """every plant must fail with the words given"""
    real = Tree(); bad, proved, _ = check(real)
    if bad: return ['the real tree: ' + b for b in bad], 0
    wrong = []; plants = 0
    def plant(what, path, old, new, words):
        nonlocal plants; plants += 1
        text = real.read(path)
        if text is None or text.count(old) != 1: wrong.append('plant "%s" does not fit any more: %s' % (what, path)); return
        got, _, _ = check(Tree({path: text.replace(old, new)}))
        if not any(words in b for b in got): wrong.append('plant "%s" is not caught' % what)
    live, table = OWN + 'effects/live_effects.cpp', CHANGES + 'effects_clean.tsv'; row = '00123456\teffect_list\tsafe\tplanted\town/x\teffect_list\tclosed'
    plant('the null test of 8685E0 is taken out (the crash of USN05)', live, 'if (kind && call<bool>(exe::fn::effects::isNearEnough, kind, {place,', 'if (call<bool>(exe::fn::effects::isNearEnough, kind, {place,', '008685E0')
    plant('the test of 8679D0 is only a comment now', live, 'if (!part) return false;', '// if (!part) return false;', '008679D0')
    plant('an empty group ends the game again', OWN + 'ai/formation.cpp', 'if (!leader || !isMobile(leader)) return;', 'if (!isMobile(leader)) return;', '00A14DD0')
    plant('a row without a proof', table, '\n008685E0\t', '\n' + row + '\t\n008685E0\t', '00123456 effect_list: no proof')
    plant('a row of the old 7 columns', table, '\n008685E0\t', '\n' + row + '\n008685E0\t', '7 columns')
    plant('the body with the guard is switched off', INI, '\n0084BF00=1', '\n0084BF00:auto_weapons=0\n0084BF00=1', 'switched off')
    plant('the module that the row names is switched off (GetInputOn: the repaired body in own/script did not run)', INI, '\n008BFD50:script_screens=0', '\n008BFD50:script_screens=0\n008C20D0:script_screens=0', '008C20D0 script_screens: the body')
    plant('a guard is dropped without a reason', table, 'Dropped on purpose: nobody reads them', 'nobody reads them', 'kind exe without')
    plant('the list of open rows grows', OPEN, '# rows', key_of(row.split('\t')) + '\n# rows', 'at most')
    plant('a merge keeps the old row beside the new one', table, '\n008685E0\t', '\n' + row + '\tan/old.cpp#f#proof\n' + row + '\ta/new.cpp#f#proof\n008685E0\t', 'stands twice')
    plant('MOD_CHANGES.tsv is forgotten', MOD, '\n008685E0\t', '\n008685E1\t', 'not up to date')
    return wrong, plants

if __name__ == '__main__':
    sys.stdout.reconfigure(errors='replace')
    if '--selftest' in sys.argv:
        wrong, plants = selftest(); print('\n'.join(wrong)); print('guard_proofs selftest: %s' % ('FAILED' if wrong else 'ok (%d planted breaks caught)' % plants)); sys.exit(bool(wrong))
    bad, proved, opened = check(Tree()); print('\n'.join(bad)); print('guard_proofs: %d rows proved, %d open, %d wrong' % (proved, opened, len(bad))); sys.exit(bool(bad))
