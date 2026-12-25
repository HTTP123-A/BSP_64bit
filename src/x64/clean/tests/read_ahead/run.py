"""run.py - small reads of a game file from a piece read ahead (imports/linux/file_posix.cpp, ReadAhead). Linux only (Windows says SKIP: its ReadFile is unchanged).
  python -B src/x64/clean/tests/read_ahead/run.py      exit 0 = all hold, every plant caught
1. 14 stories of reads and seeks against plain read / lseek.  2. four threads on one handle, plain and with ThreadSanitizer.  3. the plants (the race needs ThreadSanitizer)."""
import concurrent.futures, os, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); X = os.path.dirname(C); REPO = os.path.dirname(os.path.dirname(X)); OUT = os.path.join(REPO, 'out', 't', 'read_ahead')
REAL = os.path.join(X, 'imports', 'linux', 'file_posix.cpp')
PLANTS = [('no lock in read', 'const std::lock_guard<std::mutex> guard(lock_);\n    char* const to', 'char* const to', 'race'),
          ('the piece is taken for a later place', 'piece_.data() + at, k)', 'piece_.data() + (at ? at - 1 : 0), k)', 'same'),
          ('a seek from here counts from the start', 'method == 1 ? static_cast<int64_t>(pos_) + dist : dist', 'dist', 'same'),
          ('one byte too few of a big read', 'done += k; pos_ += k; break; }', 'done += k; pos_ += k - (k > 0); break; }', 'same'),
          ('a short piece counts as a full one', 'have_ = k;', 'have_ = static_cast<uint32_t>(piece_.size()) * (k > 0);', 'same')]

def build(name, source, tsan):
    d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True); exe = os.path.join(d, 'test')
    r = subprocess.run(['g++', '-std=c++20', '-O1', '-g1', '-Wall', '-pthread', '-no-pie'] + (['-fsanitize=thread'] if tsan else []) + ['-DFILE_POSIX_CPP="%s"' % source, '-I' + os.path.dirname(REAL), os.path.join(HERE, 'read_ahead_test.cpp'), '-o', exe], capture_output=True, text=True)
    if r.returncode: sys.exit('%s does not compile:\n%s' % (name, r.stderr[-3000:]))
    return exe

def run(exe, *a, tsan=False):
    cmd = (['setarch', os.uname().machine, '-R'] if tsan and shutil.which('setarch') else []) + [exe] + [str(x) for x in a]
    try: r = subprocess.run(cmd, capture_output=True, text=True, timeout=60)
    except subprocess.TimeoutExpired: return 9, 'FAULT no end'
    return r.returncode, r.stdout + r.stderr
def wrong(exe, kind):
    for a in [('shared',)] if kind == 'race' else [('same', s) for s in range(14)]:
        c, o = run(exe, *a, tsan=kind == 'race')
        if c or 'WARNING: ThreadSanitizer' in o: return next((l.strip() for l in o.splitlines() if 'FAULT' in l or 'WARNING: Thread' in l), 'exit %d' % c)[:120]
    return None

def main():
    if os.name == 'nt': print('READ AHEAD SKIP: Linux only'); return 0
    exe = build('real', REAL, False); ts = build('real_tsan', REAL, True); bad = 0; text = open(REAL, encoding='utf-8').read().replace('\r\n', '\n')
    for what, r in (('14 stories', wrong(exe, 'same')), ('one handle, four threads', None if not run(exe, 'shared')[0] else 'fault'), ('the same with ThreadSanitizer', wrong(ts, 'race'))): print('%s: %s' % (what, r or 'as plain read and lseek')); bad += bool(r)
    print(run(exe, 'time', exe)[1].rstrip())
    def plant(ip):
        i, (what, old, new, kind) = ip
        if text.count(old) != 1: return what, None, 'its text is there %d times' % text.count(old)
        p = os.path.join(OUT, 'plant%d.cpp' % i); open(p, 'w', encoding='utf-8').write(text.replace(old, new)); return what, wrong(build('plant%d' % i, p, kind == 'race'), kind), ''
    with concurrent.futures.ThreadPoolExecutor(5) as pool:
        for what, r, why in pool.map(plant, enumerate(PLANTS)): print('plant "%s": %s' % (what, 'caught (%s)' % r if r else 'NOT CAUGHT ' + why)); bad += not r
    print('READ AHEAD %s' % ('FAILED' if bad else 'PASS (%d plants caught)' % len(PLANTS))); return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
