# tidy_common.py - shared part of the tidy-up checks (tidy1 22.12, tidy2 23.12): ini_keys, tracked_but_ignored, dup_files, tidy_markers, doc_age, retired_readers, dead_code, dup_helpers.
# Each check computes {key: count}; tools/checks/<name>_baseline.tsv holds the numbers of the day it was added. A key above its baseline (or a new key) is a WARN.
# Owner rule: bookkeeping checks warn, never block: exit 0 even with warnings; --strict makes warnings exit 1; --selftest exits 1 only if the plants are not caught.
#   python -B tools/checks/<name>.py [--root WT] [--update] [--init] [--list] [--strict] [--selftest]
#   --init writes the first baseline (refuses to overwrite). --update lowers counts and drops keys that reached 0; it never raises or adds.
import os, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))

def git(root, *a):
    r = subprocess.run(['git', '-C', root, *a], capture_output=True, text=True, encoding='utf-8', errors='replace')
    return r.stdout

def tracked(root):
    """tracked paths (forward slashes); files removed from disk but still in the index are left out"""
    return [p for p in git(root, 'ls-files', '-z').split('\0') if p and os.path.isfile(os.path.join(root, p))]

def read_text(path, limit=2_000_000):
    try:
        if os.path.getsize(path) > limit: return ''
        return open(path, encoding='utf-8', errors='replace').read()
    except OSError: return ''

def read_base(path):
    d = {}
    if not os.path.exists(path): return None
    for ln in open(path, encoding='utf-8'):
        ln = ln.rstrip('\n')
        if not ln or ln.startswith('#'): continue
        k, _, v = ln.rpartition('\t')
        d[k] = int(v)
    return d

def write_base(path, d, head):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# %s\n# key<TAB>count; counts may only go down (python -B tools/checks/%s --update)\n' % (head, os.path.basename(path).replace('_baseline.tsv', '.py')))
        for k in sorted(d): f.write('%s\t%d\n' % (k, d[k]))

def compare(cur, base):
    """-> (warnings, improvements)"""
    warn, better = [], []
    for k, v in sorted(cur.items()):
        b = base.get(k, 0)
        if v > b: warn.append('%s: %d (baseline %d)' % (k, v, b))
    for k, b in sorted(base.items()):
        if cur.get(k, 0) < b: better.append('%s: %d -> %d' % (k, b, cur.get(k, 0)))
    return warn, better

def plant_repo(files):
    """temporary git repo with the files {path: text}; returns its root"""
    for k in ('GIT_DIR', 'GIT_WORK_TREE', 'GIT_INDEX_FILE', 'GIT_COMMON_DIR'): os.environ.pop(k, None)   # set by a git hook: they would win over the folder (temp_git_check.py)
    root = tempfile.mkdtemp(prefix='tidychk_')
    git(root, 'init', '-q')
    add_files(root, files)
    return root

def add_files(root, files):
    for p, t in files.items():
        fp = os.path.join(root, p); os.makedirs(os.path.dirname(fp), exist_ok=True)
        with open(fp, 'w', encoding='utf-8', newline='\n') as f: f.write(t)
    git(root, 'add', '-A')
    subprocess.run(['git', '-C', root, '-c', 'user.name=t', '-c', 'user.email=t@t', 'commit', '-qm', 'x'], capture_output=True)

def selftest(compute, clean, plant, want, name):
    """clean repo -> baseline; clean again gives no warning; clean + plant gives a warning whose text contains `want` (a string or a list of strings)"""
    root = plant_repo(clean); bad = []
    try:
        base = compute(root)
        w, _ = compare(compute(root), base)
        if w: bad.append('%s: clean tree warns: %s' % (name, w))
        add_files(root, plant)
        w, _ = compare(compute(root), base)
        for s in ([want] if isinstance(want, str) else want):
            if not any(s in x for x in w): bad.append('%s: plant "%s" not caught (%s)' % (name, s, w))
    finally:
        shutil.rmtree(root, ignore_errors=True)
    return bad

def main(name, compute, head, selftest_fn, extra_list=None):
    a = sys.argv[1:]
    if '--selftest' in a:
        bad = selftest_fn()
        print('\n'.join(bad) or '%s selftest: ok (plants caught)' % name); sys.exit(1 if bad else 0)
    root = os.path.abspath(a[a.index('--root') + 1]) if '--root' in a else DEFAULT_ROOT
    bpath = os.path.join(HERE, name + '_baseline.tsv')
    cur = compute(root)
    if '--list' in a:
        for k in sorted(cur): print('%s\t%d' % (k, cur[k]))
        if extra_list: extra_list(root)
    base = read_base(bpath)
    if '--init' in a:
        if base is not None: print('%s: baseline exists, not overwritten' % name); sys.exit(2)
        write_base(bpath, cur, head); print('%s: baseline written, %d keys, total %d' % (name, len(cur), sum(cur.values()))); return
    if base is None: print('WARN %s: no baseline (run --init)' % name); sys.exit(1 if '--strict' in a else 0)
    warn, better = compare(cur, base)
    if '--update' in a:
        new = {k: min(v, cur[k]) for k, v in base.items() if cur.get(k, 0) > 0}
        write_base(bpath, new, head); print('%s: baseline lowered, %d keys' % (name, len(new)))
    for w in warn: print('WARN %s: %s' % (name, w))
    for b in better: print('%s: improved %s (run --update to keep it)' % (name, b))
    print('%s: %d keys, total %d (baseline total %d)%s' % (name, len(cur), sum(cur.values()), sum(base.values()), '' if not warn else ', %d WARN' % len(warn)))
    sys.exit(1 if warn and '--strict' in a else 0)
