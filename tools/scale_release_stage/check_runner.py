"""check_runner.py - runs EVERY check of build_release.py --check, each in its own process, and prints one table (24.12, branch relcheck).

Why: build_release.py chained its checks with `rc = rc or check()`: the first failure kept every later check from running, and nothing said so
(hull_skin_check_stage never ran on a stage with any other fault). Here a check cannot stop another one: a failure, an exception, a sys.exit and a
crash of the process are all just that check's row. The table has every check that was asked for: name, PASS / FAIL, seconds, first line of the reason.
  run(names, command, around, free, log_dir) -> [(name, ok, seconds, reason)] in the order of names
    command(name)   the child's command line; the child runs that one check (child() below) and ends 0 / 1
    around(name)    a context held here, in the parent, while the child runs (missionkit_layer.earlier() ...): it is left also when the child crashes
    free            checks that read nothing another check moves for a moment and write nothing: they run beside the others (2 processes at most).
                    All others run one after the other: many take their layer's files out of the overlay for a fresh stage run and put them back
  python -B check_runner.py --selftest    planted checks: two failures, an exception, sys.exit, no memory, a killed process, a broken context: all reported"""
import contextlib, os, re, subprocess, sys, threading, time, traceback

CRASH = 3                                                        # exit code of a child whose check raised
SIGN = re.compile(r'\bFAIL|MISSED\b|NOT CAUGHT')


def child(fn):
    """the child's side: runs one check (fn() -> 0 / None = passed) and ends the process with its verdict"""
    try: rc = fn()
    except SystemExit as e:                                      # a check answers with a number; one that ends the program has not answered, not even with exit 0
        if isinstance(e.code, str): l = [x.strip() for x in e.code.splitlines() if x.strip()] or ['no text']; print('FAIL the check ended the program: %s%s\n%s' % (l[0], ' ... ' + l[-1] if len(l) > 1 else '', e.code))
        else: print('FAIL the check ended the program: exit %s without a verdict' % (e.code or 0))
        rc = 1
    except BaseException:
        sys.stdout.flush(); traceback.print_exc(); rc = CRASH
    sys.stdout.flush(); sys.stderr.flush(); os._exit(int(bool(rc)) if rc != CRASH else CRASH)


def reason(code, text):
    lines = [l.strip() for l in text.splitlines() if l.strip()]
    if any(re.match(r'(\w+\.)*MemoryError\b', l) for l in lines): return 'NO MEMORY on this PC, no verdict on the stage: run it again (--only NAME)'
    if code == CRASH: return 'CRASH ' + (lines[-1] if lines else 'without a word')
    if code != 1: return 'CRASH the process ended with code %d (0x%08X)%s' % (code, code & 0xFFFFFFFF, ': ' + lines[-1] if lines else '')
    return next((l for l in lines if SIGN.search(l)), lines[-1] if lines else 'exit 1 without a word')


def run(names, command, around=lambda n: contextlib.nullcontext(), free=(), log_dir=None, show=True):
    done, lock = {}, threading.Lock()
    def one(name):
        t = time.time(); text = ''
        try:
            with around(name):
                r = subprocess.run(command(name), stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            text = r.stdout.decode('utf-8', 'replace').replace('\r\n', '\n'); ok, why = r.returncode == 0, '' if r.returncode == 0 else reason(r.returncode, text)
        except BaseException as e: text += traceback.format_exc(); ok, why = False, 'CRASH around the check: %s: %s' % (type(e).__name__, str(e)[:200])
        if log_dir: open(os.path.join(log_dir, name + '.txt'), 'w', encoding='utf-8').write(text)
        with lock:
            done[name] = (name, ok, time.time() - t, re.sub(r'[\t\r\n]+', ' ', why)[:300])
            if show: print('==== check %s: %s (%.0f s)\n%s' % (name, 'PASS' if ok else 'FAIL', time.time() - t, text.rstrip()), flush=True)
    if log_dir: os.makedirs(log_dir, exist_ok=True)
    lanes = [[n for n in names if n not in free], [n for n in names if n in free]]
    threads = [threading.Thread(target=lambda lane=lane: [one(n) for n in lane]) for lane in lanes if lane]
    for t in threads: t.start()
    for t in threads: t.join()
    return [done.get(n, (n, False, 0.0, 'did not run')) for n in names]


def table(rows, tsv=None):
    """prints the table, writes it, returns the exit code"""
    w = max(len(r[0]) for r in rows)
    print('\n%-*s  %-4s  %6s  %s' % (w, 'check', '', 'time', 'first line of the reason'))
    for n, ok, s, why in rows: print('%-*s  %-4s  %4.0f s  %s' % (w, n, 'PASS' if ok else 'FAIL', s, why[:200]))
    bad = [r[0] for r in rows if not r[1]]
    print('CHECKS: %d run, %d PASS, %d FAIL%s' % (len(rows), len(rows) - len(bad), len(bad), ': ' + ', '.join(bad) if bad else ''), flush=True)
    if tsv: open(tsv, 'w', encoding='utf-8').write('check\tresult\tseconds\treason\n' + ''.join('%s\t%s\t%.0f\t%s\n' % (n, 'PASS' if ok else 'FAIL', s, why) for n, ok, s, why in rows))
    return 1 if bad else 0


# ---- selftest -------------------------------------------------------------------------------------------------------------------------------------
def _print(rc, *lines):
    for l in lines: print(l)
    return rc


def _raise(e): raise e


FAKE = {'good_first': lambda: _print(0, 'checks: PASS'), 'fail_early': lambda: _print(1, 'two lines', 'FAIL K1 planted early'), 'none_is_ok': lambda: None,
        'raises': lambda: {}['no such file'], 'exits_0': lambda: sys.exit(0), 'exits_text': lambda: sys.exit('data_layers: stage failed\n\nTraceback\n  KeyError: 7\n'), 'no_memory': lambda: _raise(MemoryError()), 'killed': lambda: os._exit(77),
        'bad_context': lambda: 0, 'beside': lambda: _print(time.sleep(1.0) or 0, 'beside'), 'fail_late': lambda: _print(1, 'plant hole NOT CAUGHT')}
WANT = {'fail_early': 'FAIL K1 planted early', 'raises': "CRASH KeyError: 'no such file'", 'exits_0': 'exit 0 without a verdict', 'exits_text': 'data_layers: stage failed ... KeyError: 7', 'no_memory': 'NO MEMORY on this PC',
        'killed': 'CRASH the process ended with code 77', 'bad_context': 'CRASH around the check: OSError: no input', 'fail_late': 'plant hole NOT CAUGHT'}


def selftest():
    @contextlib.contextmanager
    def around(n):
        if n == 'bad_context': raise OSError('no input')
        yield
    command = lambda n: [sys.executable, '-B', os.path.abspath(__file__), '--fake', n]
    rows = run(list(FAKE), command, around, free=('beside',), show=False); code = table(rows); bad = []
    if [r[0] for r in rows] != list(FAKE): bad.append('not every check has a row')
    for n, ok, _, why in rows:
        if ok == (n in WANT) or WANT.get(n, '') not in why: bad.append('%s: %s %r' % (n, 'PASS' if ok else 'FAIL', why))
    if code != 1: bad.append('exit code %d with failures' % code)
    good = [n for n in FAKE if n not in WANT]
    if table(run(good, command, show=False)) != 0: bad.append('exit code not 0 without failures')
    if table(run(['good_first', 'fail_late'], command, show=False)) != 1: bad.append('one failure at the end: exit code 0')
    print('CHECK RUNNER ' + ('FAIL ' + '; '.join(bad) if bad else 'PASS: %d planted failures and crashes, each with its own row and reason; exit 1 with them, 0 without' % len(WANT)))
    return 1 if bad else 0


if __name__ == '__main__':
    if sys.argv[1:2] == ['--fake']: child(FAKE[sys.argv[2]])
    if sys.argv[1:] != ['--selftest']: print(__doc__); sys.exit(2)
    sys.exit(selftest())
