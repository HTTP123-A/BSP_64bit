# doc_age.py - check (tidy1, 22.12): docs/proposals/**.md (not _done), docs/arch/*.md and docs/ROADMAP.md need a marker "status: current" or "status: done" in the first 3 lines.
# Keys: nomarker:<path> (no marker), stale:<path> (marked current, last commit older than 30 days). Count 1 each; a new key is a WARN.
# Bookkeeping: warns, never blocks (see tidy_common.py).
import os, re, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tidy_common as T
MARK = re.compile(r'status:\s*(current|done)\b', re.I)
DAYS = 30

def docs(root):
    for p in T.tracked(root):
        if not p.endswith('.md'): continue
        if (p.startswith('docs/proposals/') and not p.startswith('docs/proposals/_done/')) or (p.startswith('docs/arch/') and p.count('/') == 2) or p == 'docs/ROADMAP.md':
            yield p

def compute(root):
    out = {}; now = time.time()
    for p in docs(root):
        head = ''.join(open(os.path.join(root, p), encoding='utf-8', errors='replace').readlines()[:3])
        m = MARK.search(head)
        if not m: out['nomarker:' + p] = 1; continue
        if m.group(1).lower() == 'current':
            ts = T.git(root, 'log', '-1', '--format=%ct', '--', p).strip()
            if ts and now - int(ts) > DAYS * 86400: out['stale:' + p] = 1
    return out

def selftest():
    bad = T.selftest(compute, {'docs/proposals/a.md': '<!-- status: current -->\n# a\n', 'docs/proposals/_done/b.md': '# old\n'},
                     {'docs/arch/new.md': '# no marker\n'}, 'nomarker:docs/arch/new.md', 'doc_age')
    return bad

if __name__ == '__main__': T.main('doc_age', compute, 'docs without a status marker / marked current and untouched for 30 days', selftest)
