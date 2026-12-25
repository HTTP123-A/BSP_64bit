"""run.py - the tests of the owner lookup (own/shared/handles.h).
  python3 -B src/x64/clean/tests/owners/run.py [--bench]
owners_test (g++, cl): the new Owners against the old one. owners_race (g++): of() without a lock, with and without ThreadSanitizer.
Every plant is a wrong change of handles.h that one of them must catch. On Linux all runs start side by side (about a minute)."""
import concurrent.futures, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); CLEAN = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(CLEAN)))
OUT = os.path.join(REPO, 'out', 't', 'owners'); WIN = os.name == 'nt'; HANDLES = os.path.join(CLEAN, 'own', 'shared', 'handles.h')
GAME = ['-DBSP_CHECK_ADDRESSES', '-DBSP_LINUX_BOOT']                         # the player's Linux build (linux/boot/rows.mk)
PUBLISH = 'table_.store(table, std::memory_order_release);'
PUT = '''entries[i].name.store(nextUse(name) | kTaken | address, std::memory_order_release);
        entries[i].owner.store(owner, std::memory_order_release);'''
TEST = [  # plants for owners_test: name, old text, new text
    ('an ended place stops a search', 'if (!(name & kTaken)) return nullptr;', 'if (!entry.owner.load()) return nullptr;'),
    ('a new table is not published', PUBLISH, ''),
    ('the generation does not move on', 'if (++slot.generation == 0) slot.generation = 1;     // old handles', '// old handles'),
    ('a place in the middle becomes empty', 'if (entries[(i + 1) & table->mask].name.load(std::memory_order_relaxed) & kTaken) return;', ''),
    ('ended places are never empty again', "entries[i].name.store(nextUse(name), std::memory_order_release);\n            --table->taken;", 'return;'),
    ('an ended owner still counts as living', 'byOwner_.erase(slot.owner);', ''),
    ('an ended owner is still found', 'index_.clear(address);', ''),
]
RACE = [  # plants for owners_race
    ('the table is published without order', PUBLISH, 'table_.store(table, std::memory_order_relaxed);'),
    ('a name and its owner are published without order', PUT, PUT.replace('release', 'relaxed')),
    ('the old table is freed at once', PUBLISH, PUBLISH + ' if (old) { table->older = old->older; ownerRelease(old); }'),
    ('the name is not read again', 'return entry.name.load(std::memory_order_relaxed) == name ? owner : nullptr;', 'return owner;'),
]


def include(name, change):
    """a folder with its own handles.h (changed), to be found before the real one"""
    d = os.path.join(OUT, name, 'inc', 'own', 'shared'); os.makedirs(d, exist_ok=True); text = open(HANDLES, encoding='utf-8').read()
    if text.count(change[0]) != 1: sys.exit('plant text found %d times: %s' % (text.count(change[0]), change[0]))
    text = text.replace(*change).replace('#include "word_watch.h"', '#include "%s/own/shared/word_watch.h"' % CLEAN.replace('\\', '/'))
    open(os.path.join(d, 'handles.h'), 'w', encoding='utf-8').write(text); return os.path.join(OUT, name, 'inc')


def build(source, name, flags=(), change=None):
    d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True); exe = os.path.join(d, 'test.exe'); src = os.path.join(HERE, source); inc = ([include(name, change)] if change else []) + [CLEAN]
    if WIN:
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        cmd = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O2', '/W3', '/Fo' + d + '\\', '/Fe' + exe, *flags, *['/I' + i for i in inc], src]; env = toolchain.env()
    else: cmd = ['g++', '-std=c++20', '-O2', '-g', '-Wall', '-pthread', *flags, *['-I' + i for i in inc], src, '-o', exe]; env = None
    r = subprocess.run(cmd, env=env, capture_output=True, text=True, errors='replace')
    if r.returncode: sys.exit('%s does not compile:\n%s' % (name, (r.stdout + r.stderr)[-3000:]))
    return exe


def run(exe, *words, limit=300):
    env = dict(os.environ, TSAN_OPTIONS='halt_on_error=1 exitcode=66')
    try: r = subprocess.run((['setarch', '-R'] if '_tsan' in exe else []) + [exe, *words], capture_output=True, text=True, errors='replace', env=env, timeout=limit)
    except subprocess.TimeoutExpired: return 999, 'no end after %d s' % limit
    return r.returncode, r.stdout + r.stderr


def line(text): return next((l.strip() for l in text.splitlines() if 'FAIL' in l or 'WARNING: ThreadSanitizer' in l or 'native64:' in l), (text.strip().splitlines() or ['(no text)'])[-1])[:200]


def job(j):
    what, source, name, flags, change, words, good = j; code, text = run(build(source, name, flags, change), *words); ok = good(code, text)
    return ok, '%-4s %-62s %s' % ('ok' if ok else 'BAD', what, line(text) if change or name == 'dead' else ' | '.join(text.strip().splitlines()[-3:])[:300])


def main():
    if '--bench' in sys.argv: print(run(build('owners_bench.cpp', 'bench', ['/DNDEBUG'] if WIN else GAME))[1].rstrip()); return 0
    passed = lambda c, t: c == 0 and 'PASS' in t; fails = lambda c, t: c == 1 and 'FAIL' in t
    raced = lambda c, t: c == 66 and 'data race' in t or fails(c, t); jobs = []
    for seed in ('1', '2') if WIN else ('1', '2', '3', '4'): jobs.append(('new against old, seed ' + seed, 'owners_test.cpp', 'test' + seed, [] if WIN else GAME, None, ['20000', seed], passed))
    for i, (what, a, b) in enumerate(TEST): jobs.append(('plant: ' + what, 'owners_test.cpp', 'plant%d' % i, [] if WIN else GAME, (a, b), ['20000', '1'], fails))
    if not WIN:
        jobs.append(('the shell of an ended owner (each block has its own pages)', 'owners_test.cpp', 'dead', ['-DBSP_CHECK_ADDRESSES'], None, ['dead'], lambda c, t: c == -6 and 'a pointer to an owner that has ended' in t))
        tsan = ['-fsanitize=thread']
        jobs += [('race, ThreadSanitizer', 'owners_race.cpp', 'race_tsan', tsan, None, ['8'], passed), ('race, plain', 'owners_race.cpp', 'race', GAME, None, ['8'], passed)]
        for i, (what, a, b) in enumerate(RACE): jobs.append(('plant: ' + what, 'owners_race.cpp', 'race%d' % i + ('' if i == 3 else '_tsan'), GAME if i == 3 else tsan, (a, b), ['8'], raced))
    with concurrent.futures.ThreadPoolExecutor(1 if WIN else 32) as pool: results = list(pool.map(job, jobs))
    print('\n'.join(t for _, t in results)); bad = sum(not ok for ok, _ in results)
    print('OWNERS %s (%d runs, %d plants)' % ('FAILED: %d' % bad if bad else 'PASS', len(results), sum('plant' in t for _, t in results))); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
