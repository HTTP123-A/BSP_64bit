"""run.py - offline tests of the faults the sweep of all missions met on 23.12 (ops/ultra/f6_sweep_patches): data or a moment in which the exe itself reads through
address 0 or calls its own error stop. Each group runs our row (own/...) against the frozen translation where the exe can go on, and alone where it cannot.
  python -B src/x64/clean/tests/sweep/run.py [GROUP ...] [--plant] [--pool] [--rounds N] [--seed N]        groups cases_*.cpp, plants_*.tsv: see tests/ship_step/run.py
  enum        a word in a scene that is not in its enum (CHG06)
  fort        a building without a place for its fire, or without fires (BSM02)
  (objectives with a unit that is gone, USN04: own/script/objective_targets.cpp, tests/lua_handles/objective_targets_test.cpp)
  answers     an order target for the game: one place for each thread and answer (JM07): answer_places_test.cpp, own/shared/answer_places.h with eight threads
at once, and that the director still answers through it
  shares      how close the squadrons of the level bombers fly (USN09, 25.12): one table, asked by all job threads: shares_test.cpp, own/weapons/bomb_sight.h. No game, no install. cl (Windows) and g++ (Linux)."""
import importlib.util, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); CLEAN = os.path.dirname(os.path.dirname(HERE))
spec = importlib.util.spec_from_file_location('ship_run', os.path.join(CLEAN, 'tests', 'ship_step', 'run.py')); S = importlib.util.module_from_spec(spec); spec.loader.exec_module(S)
S.HERE = HERE; S.OUT = os.path.join(S.T.REPO, 'out', 't', 'sweep'); S.LAID = os.path.join(S.OUT, 'laid')
HEADER = CLEAN + '/own/shared/answer_places.h'
SHARES = CLEAN + '/own/weapons/bomb_sight.h'
LOCK = '    Now step(std::uint32_t squadron, bool open, float now) {\n        const std::lock_guard<std::mutex> guard(lock_);\n'
UNLOCKED = [('no lock around the table of the squadrons', LOCK, LOCK.split('\n')[0] + '\n')]
PLACES = [('one place for all threads', 'static thread_local T* const ring', 'static T* const ring'),
          ('one place for all answers', 'ring + next++ % kPlaces', 'ring')]


def places(name, plant=None, header=HEADER, test='answer_places_test.cpp'):
    """builds and runs the test with the header (or a wrong copy of it) -> (exit code, output)"""
    d = os.path.join(S.OUT, 'places_' + re.sub(r'\W', '_', name)); os.makedirs(d, exist_ok=True); text = open(header, encoding='utf-8').read(); own = os.path.basename(header)
    if plant:
        if text.count(plant[0]) != 1: return 2, 'text found %d times in %s' % (text.count(plant[0]), own)
        text = text.replace(plant[0], plant[1])
    open(d + '/' + own, 'w', encoding='utf-8').write(text); src = HERE + '/' + test; exe = d + '/test.exe'
    if S.T.WIN: cmd, env = [S.toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O2', '/I' + d, '/Fo' + d + '/', '/Fe' + exe, src], S.toolchain.env()
    else: cmd, env = ['g++', '-std=c++20', '-O2', '-pthread', '-I' + d, '-o', exe, src], None
    r = subprocess.run(cmd, env=env, capture_output=True, text=True, errors='replace')
    if r.returncode: return 2, 'does not compile\n' + (r.stdout + r.stderr)[-2000:]
    r = subprocess.run([exe], capture_output=True, text=True, timeout=120); return r.returncode, r.stdout


def main():
    pool = '--pool' in sys.argv                                              # player.py's checks: the plants of `answers` only (all others: 4 minutes), and no fault where the private translation is not
    if pool: sys.argv.remove('--pool')
    bad = 0; groups = [a for i, a in enumerate(sys.argv[1:], 1) if not a.startswith('--') and sys.argv[i - 1] not in ('--rounds', '--seed')]
    if not groups or 'answers' in groups:
        code, out = places('clean'); print(out.rstrip()); bad |= code != 0
        if not re.search(r'copyForGame\(const OrderTarget& target\) \{[^}]*return AnswerPlaces<OrderTarget, &poolAllocate>::put\(target\);', open(CLEAN + '/own/weapons/director/director_queue.cpp', encoding='utf-8').read()):
            print('FAIL director_queue.cpp: copyForGame does not answer through AnswerPlaces'); bad = 1
        if (pool or '--plant' in sys.argv) and not code:
            for name, old, new in PLACES:
                code, out = places(name, (old, new)); caught = code == 1 and 'FAIL' in out; bad |= not caught
                print('plant %-60s %s' % (name, 'caught' if caught else 'NOT CAUGHT (%d) %s' % (code, out[-300:])))
    if not groups or 'shares' in groups:
        code, out = places('shares', None, SHARES, 'shares_test.cpp'); print(out.rstrip()); bad |= code != 0
        if (pool or '--plant' in sys.argv) and not code:
            for name, old, new in UNLOCKED:                                      # an open table crashes or hands out nonsense: any end but a good one counts, not a text that is gone
                code, out = places(name, (old, new), SHARES, 'shares_test.cpp'); caught = code not in (0, 2); bad |= not caught
                print('plant %-60s %s' % (name, 'caught' if caught else 'NOT CAUGHT (%d) %s' % (code, out[-300:])))
    if groups and not set(groups) - {'answers', 'shares'}: return bad
    if pool:
        try: S.T.store()
        except SystemExit as no: print('sweep: enum and fort NOT RUN: %s' % no); return bad
    for g in ('answers', 'shares'):
        if g in groups: sys.argv.remove(g)
    return S.main('SWEEP') or bad


if __name__ == '__main__': sys.exit(main())
