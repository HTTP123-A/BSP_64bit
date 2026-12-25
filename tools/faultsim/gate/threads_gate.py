"""threads_gate.py - gate step U7 (25.12): tables of our own C++ that several workers of the frame reach at once. The judge runs one thread, so it never saw the table of the bomb
sight without a lock that ended USN09. Three looks:
  1. tools/checks/shared_tables.py: a static table that a job can reach and that nobody listed in shared_tables.tsv fails: a new hook is found by itself
  2. every file with a table marked "locked" there (two threads meet) has a thread test (mem_review/NAME_test.cpp with together( or -fsanitize=thread, that includes the file) or
     stands in thread_open.txt = known to have none. A file in neither fails; the open ones are counted in the line of the step
  3. those tests run on the judge machine (ThreadSanitizer / address sanitizer), and every plant of plants.tsv (the code without its lock) must be caught
A test calls the hook from several threads with objects made for it: it needs a person who knows what the hook reads. What it can not tell: races on the game's own objects.
  python -B threads_gate.py selftest | list TREE"""
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); OPEN = os.path.join(HERE, 'thread_open.txt'); TESTS = 'src/x64/clean/tests/mem_review'
def locked(tsv): return sorted({l.split('\t')[0] for l in tsv.splitlines() if l and l[0] != '#' and l.split('\t')[2] == 'locked'})
def is_thread_test(text): return 'together(' in text or '-fsanitize=thread' in text
def covered(path, texts): return any('"../../%s"' % p in t for t in texts for p in (path, os.path.splitext(path)[0] + '.cpp'))   # a header also through the .cpp of the same name
def coverage(tsv, texts, opened):
    """-> (files with a test, known without, new without)"""
    texts = [t for t in texts if is_thread_test(t)]; has = [p for p in locked(tsv) if covered(p, texts)]; rest = [p for p in locked(tsv) if p not in has]
    return has, [p for p in rest if p in opened], [p for p in rest if p not in opened]
def read(p): return open(p, encoding='utf-8', errors='replace').read()
def of_tree(tree):
    d = os.path.join(tree, TESTS); tests = {f[:-9]: read(os.path.join(d, f)) for f in sorted(os.listdir(d)) if f.endswith('_test.cpp')}
    opened = {l.strip() for l in read(OPEN).splitlines() if l.strip() and l[0] != '#'}
    return coverage(read(os.path.join(tree, 'tools/checks/shared_tables.tsv')), tests.values(), opened), [n for n, t in tests.items() if is_thread_test(t)]
def files(tree, rev):
    """what the tests are built from: src without the renderer's bodies"""
    names = subprocess.run(['git', '-C', tree, 'ls-tree', '-r', '--name-only', rev, 'src', 'tools/build'], capture_output=True, text=True, encoding='utf-8').stdout.splitlines()
    return [n for n in names if not n.startswith('src/x64/renderer/') or n.endswith('.h')]
def run(tree, rev, put, ssh, temp):
    """-> (True / False / None = could not look, text)"""
    if not os.path.isfile(os.path.join(tree, 'tools/checks/shared_tables.tsv')): return None, 'the tree has no tools/checks/shared_tables.tsv'
    s = subprocess.run([sys.executable, '-B', os.path.join(tree, 'tools/checks/shared_tables.py')], capture_output=True, text=True, encoding='utf-8', errors='replace')
    new = s.stdout.strip().splitlines()[1:] if s.returncode == 1 and not s.stderr.strip() else []
    if s.returncode and not new: return None, 'shared_tables.py did not run: %s' % (s.stderr.strip().splitlines() or ['exit %d' % s.returncode])[-1][:200]
    (has, opened, untested), names = of_tree(tree)
    import io, tarfile
    lst = files(tree, rev); tar = os.path.join(temp, 'gate_threads_%d.tar' % os.getpid()); d = '/dev/shm/fsd.thr_%s' % rev
    spec = os.path.join(temp, 'gate_threads_%d.idx' % os.getpid()); env = dict(os.environ, GIT_INDEX_FILE=spec)       # an index of its own: the command line is too short for the names
    ls = subprocess.run(['git', '-C', tree, 'ls-tree', '-r', rev, 'src', 'tools/build'], capture_output=True).stdout.splitlines(); keep = set(x.encode() for x in lst)
    subprocess.run(['git', '-C', tree, 'update-index', '--index-info'], input=b'\n'.join(l for l in ls if l.split(b'\t', 1)[1] in keep) + b'\n', env=env, capture_output=True)
    t = subprocess.run(['git', '-C', tree, 'write-tree'], env=env, capture_output=True, text=True).stdout.strip()
    if not t or subprocess.run(['git', '-C', tree, 'archive', '--format=tar', '-o', tar, t], capture_output=True).returncode: return None, 'git archive of the sources failed'
    r = put([(tar, 't.tar')], d)
    for f in (tar, spec):
        try: os.remove(f)
        except OSError: pass
    if getattr(r, 'returncode', 0): return None, 'the sources did not reach the judge machine: %s' % str(getattr(r, 'stderr', ''))[-150:]
    r = ssh('PATH=${PATH#*/toolbin:}; cd %s && tar xf t.tar && rm t.tar && MEM_REVIEW_JOBS=2 timeout 3000 nice -n 19 python3 -B %s/run.py %s 2>&1; cd /; rm -rf %s' % (d, TESTS, ' '.join(names), d), timeout=3600)
    # (without toolbin: only the compiler of the system brings the sanitizers)
    out = r.stdout.strip().splitlines(); last = out[-1] if out else ''
    if not last.startswith('mem_review: '): return None, 'the thread tests gave no verdict (exit %s): %s' % (r.returncode, (last or r.stderr)[-200:])
    bad = [l.strip() for l in out if ('FAIL ' in l and ' CAUGHT by ' not in l) or 'MISSED' in l or 'does not build' in l or 'no plant in' in l or 'times in the file' in l]
    if not last.startswith('mem_review: PASS') and not bad: bad = out[:-1][-4:]
    if os.environ.get('U7_SHOW'): print('\n'.join(out))
    good = last.startswith('mem_review: PASS') and not new and not untested
    return good, '%d thread tests, %s; %d files where threads meet: %d tested, %d known without a test%s%s%s' % (len(names), last[12:], len(has) + len(opened) + len(untested), len(has), len(opened),
        '; NEW without a test: ' + ' '.join(untested[:8]) if untested else '', '; tables nobody listed: ' + '; '.join(new[:4])[:300] if new else '', '; ' + '; '.join(bad[:4])[:500] if bad else '')
def selftest():
    tsv = '# head\nown/a.cpp\tg_a\tlocked\t1\tx\nown/b.h\tg_b\tlocked\t2\tx\nown/c.h\tg_c\tone thread\t3\tx\nown/d.h\tg_d\tlocked\t3\tx\n'
    texts = ['#include "../../own/a.cpp"\n together(8, 1, f)', '#include "../../own/b.h"\n plain test']
    assert coverage(tsv, texts, {'own/d.h'}) == (['own/a.cpp'], ['own/d.h'], ['own/b.h']), 'planted: a file where threads meet with no thread test must be named'
    assert coverage(tsv, texts, set())[2] == ['own/b.h', 'own/d.h'], 'planted: a new file must not hide in the open list'
    print('threads_gate ok: 2 plants caught'); return 0
if __name__ == '__main__':
    if sys.argv[1:] == ['selftest']: sys.exit(selftest())
    if len(sys.argv) != 3 or sys.argv[1] != 'list': print(__doc__); sys.exit(2)
    (h, o, n), names = of_tree(sys.argv[2]); print('tests: ' + ' '.join(names)); print('tested: ' + ' '.join(h)); print('known without: %d' % len(o)); print('\n'.join('NEW ' + x for x in n)); sys.exit(1 if n else 0)
