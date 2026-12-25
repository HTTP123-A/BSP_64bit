"""runtime_library_flight.py LOG ROWS_LIST [CALLS] - did the game of this flight run our C library (src/x64/clean/own/runtime_library)?
LOG = guest64.log, ROWS_LIST = rows_list.txt (G64_ROWS_LIST), CALLS = calls.txt of a count flight (boot/count_calls.txt; optional).
PASS: every row of the folder runs (address and module in ROWS_LIST), the log refuses none of them and shows the three start markers 'done', no STOP, and in
CALLS the 16 __finally parts of the translation have no call (only the functions we rewrote call them).  --selftest: the plants below."""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PARTS = 'BF6FEF BF80F5 BF8384 BFB479 BFB7A6 C00730 C051AE C0CC9D C0D096 C0D244 C0DBBB C165D7 C16725 C1C2FB C27FB7 C2807A'.split()
MARKS = ('C053DC', 'C0D36C', 'BFBC47')


def ours():
    rows = {}
    for p in glob.glob(ROOT + '/src/x64/clean/own/runtime_library/*.cpp'):
        for va, module in re.findall(r'^    \{0x([0-9A-F]+), "(\w+)"', open(p, encoding='utf-8').read(), re.M): rows[va.zfill(8)] = module
    return rows


def judge(want, log, rows, calls):
    bad = []
    runs = dict(l.split()[:2] for l in rows if l.strip())
    missing = [va for va, module in want.items() if runs.get(va) != module]
    if missing: bad.append('%d rows do not run: %s' % (len(missing), ' '.join(missing[:12])))
    text = '\n'.join(log)
    for l in log:
        if 'refused' in l and any(va in l or va[2:] in l for va in want): bad.append('refused: ' + l.strip()[:160])
        if re.search(r'\bSTOP\b', l): bad.append('stop: ' + l.strip()[:160])
    for va in MARKS:
        if not re.search(r'MARK %s .*: done' % va, text): bad.append('no marker of %s in the log' % va)
    if calls is not None:
        counted = {l.split()[0][-6:].upper(): int(l.split()[1]) for l in calls if l.strip()}
        if not any(counted.get(va[2:]) for va in want): bad.append('the calls file counts no function of the library: not a count flight of all addresses')
        ran = [va for va in PARTS if counted.get(va)]
        if ran: bad.append('parts of the translation ran: ' + ' '.join(ran))
    return bad


def selftest():
    want = {'00BF6FB9': 'runtime_startup', '00C053DC': 'runtime_threads'}
    log = ['MARK %s x: done, eax 1' % va for va in MARKS]; rows = ['00BF6FB9 runtime_startup', '00C053DC runtime_threads']; calls = ['00BF6FB9 12', '00BF6FEF 0']
    assert not judge(want, log, rows, calls) and not judge(want, log, rows, None)
    plants = {'row off': (log, rows[:1], calls), 'other module': (log, [rows[0], '00C053DC crt_memory'], calls), 'refused': (log + ['set_fn 00C053DC startThreads refused: belongs to mark'], rows, calls), 'stop': (log + ['STOP: x'], rows, calls),
              'marker': (log[1:], rows, calls), 'part ran': (log, rows, calls + ['00C27FB7 3']), 'empty count': (log, rows, ['00401010 5'])}
    for name, p in plants.items(): assert judge(want, *p), 'planted fault not caught: ' + name
    assert len(ours()) == 129, len(ours())                                  # 120 of G2 and the nine of guestrep2 (malloc, free, operator new, __try frames, random draws)
    print('runtime_library_flight selftest PASS, %d plants caught' % len(plants))


def main():
    a = sys.argv[1:]
    if a == ['--selftest']: selftest(); return 0
    lines = [open(p, encoding='utf-8', errors='replace').read().splitlines() for p in a]
    bad = judge(ours(), lines[0], lines[1], lines[2] if len(lines) > 2 else None)
    print('\n'.join(bad)); print('RUNTIME LIBRARY %s: %d rows%s' % ('FAIL' if bad else 'PASS', len(ours()), '' if len(lines) > 2 else ' (no calls file: the __finally parts were not looked at)')); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
