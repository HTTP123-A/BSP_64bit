#!/usr/bin/env python3
"""never_run.py - which translated functions never ran in the count flights of a40_sweep.py --count (docs/roadmap/RETIRE_GUEST.md P3).

  python3 -B never_run.py --census census.tsv --sweep DIR [--sweep DIR ...] --out retire_never_run.tsv [--ran ran.tsv]
  python3 -B never_run.py --selftest

census.tsv = output of tools/retire/census.py on the tree the package was built from; a function is asked about when its status is lifted_runs (compiled
from the translation, no C++ row on). DIR = the --out folder of a sweep (sweep.tsv, runs/NAME/calls.txt.gz: ADDRESS calls). Every flight with a
calls.txt adds the functions that ran in it; the header says how many missions were played to their end (PASS) and how many flights stopped early.
"Never ran" means: not in these flights (missions with an idle player, menu walks). It is a list of candidates to look at, not proof that nothing calls them.
"""
import collections, csv, glob, gzip, os, sys


def read_calls(path):
    out = {}
    with gzip.open(path, 'rt', errors='replace') as f:
        for l in f:
            p = l.split()
            if len(p) == 2:
                out[p[0].upper()] = int(p[1])
    return out


def judge(census, flights):
    """census: rows; flights: {name: {address: calls}} -> (never, not_counted, ran {address: [flights, calls]}, new per flight)"""
    ask = [r for r in census if r['status'] == 'lifted_runs']; ran = {}; counted = None; order = []
    names = {r['addr'].upper() for r in ask}
    for n in sorted(flights):
        c = flights[n]; counted = set(c) if counted is None else counted & set(c); new = 0
        for a, k in c.items():
            if k and a in names:
                if a not in ran:
                    ran[a] = [0, 0]; new += 1
                ran[a][0] += 1; ran[a][1] += k
        order.append((n, new))
    counted = counted or set()
    never = [r for r in ask if r['addr'].upper() not in ran and r['addr'].upper() in counted]
    blind = [r for r in ask if r['addr'].upper() not in ran and r['addr'].upper() not in counted]
    return never, blind, ran, order


def selftest():
    row = lambda a, s='lifted_runs': dict(addr=a, status=s, subsystem='x', lifted_lines='1', rdata='0', data='0', bss='0', name='n' + a)
    census = [row('00000001'), row('00000002'), row('00000003'), row('00000004'), row('00000005', 'own_on')]
    fl = {'A': {'00000001': 3, '00000002': 0, '00000003': 0, '00000005': 0}, 'B': {'00000001': 0, '00000002': 0, '00000003': 1, '00000005': 0}}
    never, blind, ran, order = judge(census, fl)
    ok = [r['addr'] for r in never] == ['00000002'] and [r['addr'] for r in blind] == ['00000004'] and ran == {'00000001': [1, 3], '00000003': [1, 1]}
    # plant: the flight that ran function 3 is left out -> 3 must come up as never run
    p = judge(census, {'A': fl['A']})[0]
    caught = [r['addr'] for r in p] == ['00000002', '00000003']
    print('never_run selftest: %s, plant (a flight left out) %s' % ('ok' if ok else 'FAILED', 'seen' if caught else 'NOT SEEN')); return 0 if ok and caught else 1


def main():
    a = sys.argv[1:]
    if '--selftest' in a:
        return selftest()
    val = lambda k: [a[i + 1] for i, x in enumerate(a[:-1]) if x == k]
    census = list(csv.DictReader(open(val('--census')[0], encoding='utf-8'), delimiter='\t')); flights = {}; verdicts = collections.Counter(); passed = []
    for d in val('--sweep'):
        last = {l.split('\t')[0]: l.split('\t')[1] for l in open(d + '/sweep.tsv', encoding='utf-8') if l.count('\t') > 1}
        for p in glob.glob(d + '/runs/*/calls.txt.gz'):
            n = os.path.basename(os.path.dirname(p)); flights[n] = read_calls(p); verdicts[last.get(n, '?')] += 1; passed += [n] * (last.get(n) == 'PASS')
    never, blind, ran, order = judge(census, flights); total = len(never) + len(blind) + len(ran)
    if not flights or not ran:
        print('NO DATA: %d flights with calls.txt' % len(flights)); return 1
    miss = [n for n in passed if n.startswith('M_')]
    half = judge(census, {n: flights[n] for n in sorted(flights)[::2]})[0]
    head = ['# Translated exe functions (census status lifted_runs: compiled from the translation, no C++ row on) that NEVER ran in %d count flights' % len(flights),
            '# (%d missions of 180 s with an idle player, %d menu walks, %d other flights that ended early; package RETIRE_B2011 = B20.11, A40 Wine/DXVK, logic only; verdicts %s).' % (len(miss), len(passed) - len(miss), len(flights) - len(passed), dict(verdicts)),
            '# %d asked: %d ran, %d never ran, %d not in the counter (left out here). With every second flight only, %d would be on this list.' % (total, len(ran), len(never), len(blind), len(half)),
            '# Candidates to look at, not proof: online play, rare events and what a player does himself do not happen in these flights. Made by tools/a40/never_run.py.']
    never.sort(key=lambda r: (r['subsystem'], -int(r['lifted_lines'] or 0), r['addr']))
    with open(val('--out')[0], 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(head) + '\nsubsystem\taddress\tlifted_lines\trdata_refs\tdata_refs\tbss_refs\tname\n')
        for r in never:
            f.write('\t'.join((r['subsystem'], r['addr'], r['lifted_lines'], r['rdata'], r['data'], r['bss'], r['name'])) + '\n')
    if val('--ran'):
        by = {r['addr'].upper(): r for r in census}
        with open(val('--ran')[0], 'w', encoding='utf-8', newline='\n') as f:
            f.write('subsystem\taddress\tflights\tcalls\tlifted_lines\tname\n')
            for x, (n, k) in sorted(ran.items(), key=lambda t: -t[1][1]):
                f.write('\t'.join((by[x]['subsystem'], x, str(n), str(k), by[x]['lifted_lines'], by[x]['name'])) + '\n')
    print('\n'.join(head)); lines = lambda rows: sum(int(r['lifted_lines'] or 0) for r in rows)
    print('lifted lines never run: %d' % lines(never)); c = collections.Counter(r['subsystem'] for r in never)
    print('by subsystem: ' + ', '.join('%s %d' % x for x in c.most_common(14)))
    print('new functions by flight (last 12): ' + ', '.join('%s %d' % x for x in order[-12:])); return 0


if __name__ == '__main__':
    sys.exit(main())
