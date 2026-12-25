# dup_helpers.py - check (tidy2, 23.12): the same small helper written out in more than one file. An inline / static function (or template) of
# src/ whose whole text (comments and spacing ignored, at least 60 characters) is the same in two or more files is one group.
# Key = <name>|<file>|<file>..., value = number of files. A new group, or one more copy of a known one, is a WARN: put the helper in one header
# and include it (tidy2 did that for LoadAcquire / StoreRelease of entry_x64/common: acq_rel.h).
# Left out as in dead_code.py: _retired/, vendor/, generated code (own/generated_*, own/lanec_*, *_calls.h, marshal_*.h), the Linux compat
# shims, upstream third-party code. Today's groups are the baseline (mostly the lifted *_env.h / *_lift.h families of src/game).
# Bookkeeping: warns, never blocks (see tidy_common.py).  python -B tools/checks/dup_helpers.py [--list] [--update] [--strict] [--selftest]
import collections, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tidy_common as T
import dead_code as D
MIN = 60

def bodies(text):
    """(name, normalised text) of every inline / static function definition in text"""
    for m in D.DEF.finditer(text):
        i, d = m.end() - 1, 0
        for j in range(i, len(text)):
            c = text[j]
            if c == '{': d += 1
            elif c == '}':
                d -= 1
                if d == 0: break
        else: continue
        body = re.sub(r'\s+', ' ', re.sub(r'//[^\n]*|/\*.*?\*/', '', text[m.start():j + 1], flags=re.S)).strip()
        if len(body) >= MIN and m.group(1) not in D.NOT_FN: yield m.group(1), body

def compute(root):
    groups = collections.defaultdict(set)
    for p in T.tracked(root):
        if not p.startswith('src/') or not p.endswith(('.cpp', '.h', '.inc', '.inl', '.c', '.cc', '.hpp')) or D.SKIP.search(p): continue
        t = T.read_text(os.path.join(root, p), 3_000_000)
        if '{' not in t: continue
        for n, b in bodies(t): groups[(n, b)].add(p)
    return {'|'.join([n] + sorted(fs)): len(fs) for (n, _), fs in groups.items() if len(fs) > 1}

def selftest():
    helper = 'inline unsigned LoadAcquire(const volatile unsigned* p) { const unsigned v = *p; _ReadWriteBarrier(); return v; }\n'
    other = 'inline unsigned LoadAcquire(const volatile unsigned* p) { return *p; /* plain */ }\n'
    clean = {'src/one/acq_rel.h': '#pragma once\n' + helper, 'src/two/link.h': '#pragma once\n' + other,
             'src/one/generated_x/y_calls.h': helper}
    return T.selftest(compute, clean, {'src/three/copy.h': '#pragma once\n// a copy\n' + helper.replace(' { ', ' {\n    ')},
                      'LoadAcquire|src/one/acq_rel.h|src/three/copy.h', 'dup_helpers')

if __name__ == '__main__': T.main('dup_helpers', compute, 'inline / static helpers whose whole text is in more than one file', selftest)
