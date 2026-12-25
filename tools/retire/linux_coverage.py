"""linux_coverage.py - which functions of the exe ran in the count flights of the native Linux build (linux_fly.sh), and what ran there: our C++, a machine-written row or the translation.

  python -B linux_coverage.py count-list GEN FILE [--leave-out ADDRESS]    run/boot/count_calls.txt: '*' + every address of GEN/g_table.cpp
  python -B linux_coverage.py tables TREE GEN_ALL GEN_BUILT FLIGHTS OUT    the tables (OUT/*.tsv, OUT/tables.md); FLIGHTS = the OUT of linux_fly.sh with flights.tsv of linux_verdict.py
      [GCOV_OUT GCOV_FLIGHTS]                                              also the translated bodies that ran under a C++ row (OUT and FLIGHTS of the gcov call)
  python -B linux_coverage.py gcov TREE GEN_BUILT NOTES FLIGHTS OUT        the cross-check: FLIGHTS/NAME/gcda (a program whose core is built with --coverage) against calls.txt of the same flight
  python -B linux_coverage.py --selftest

GEN_ALL = the translation with every body (the frozen store), GEN_BUILT = the one compiled into the game (core/gen of the lane: unreachable bodies cut), TREE = the sources the lane was built from.
Kinds, from the game's own list of running rows (G64_ROWS_LIST, rows_on.py): hand = our C++; registers = ours, on the exe's registers and stack; offsets = port with field numbers;
machine = written by a tool from the exe and checked in (own/generated_*, lanec_*, auto*); LIFTED = no row on, the body compiled from bsp_guest.exe at build time.
Lines = lines of the lifted body, for every kind (one yardstick). Work = calls x lines: a proxy for time, no timing. A mission flight weighs the same as every other one.
An address that a flight did not count is NOT COUNTED, never "did not run"."""
import collections, csv, glob, gzip, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
KINDS = ('hand', 'registers', 'offsets', 'machine', 'LIFTED', 'unplaced')
BODY = re.compile(r'^void f_([0-9A-F]{8})\(Cpu& c\) \{'); SLOT = re.compile(r'\bs_([0-9A-F]{8})\b')


def table_addresses(gen):
    return re.findall(r'^void f_([0-9A-F]{8})\(Cpu&\);', open(gen + '/g_table.cpp', encoding='utf-8').read(), re.M)


def read_calls(path):
    """{address: calls}; an address that stands twice is a fault of the counter"""
    out = {}
    for l in (gzip.open(path, 'rt') if path.endswith('.gz') else open(path)):
        a, n = l.split()
        if a in out: raise SystemExit('%s: %s stands twice' % (path, a))
        out[a] = int(n)
    return out


def bodies(gen):
    """{address: (file, first line, lines)} and {address: the slots its body names}"""
    where, names = {}, collections.defaultdict(set)
    def one(path):
        found, cur = [], None
        for i, l in enumerate(open(path, encoding='utf-8', errors='replace'), 1):
            m = BODY.match(l)
            if m: cur = [m[1], i, 0, set()]; found.append(cur)
            if cur: cur[2] += 1; cur[3].update(SLOT.findall(l))
        return os.path.basename(path), found
    files = [p for p in sorted(glob.glob(gen + '/g_*.cpp')) if not p.endswith(('g_table.cpp', 'g_k2dead.cpp'))]
    with ThreadPoolExecutor(16) as pool:
        for name, found in pool.map(one, files):
            for a, first, n, slots in found: where[a] = (name, first, n); names[a] = slots - {a}
    return where, names


def kind_of(row):
    if row['status'] == 'lifted_runs': return 'LIFTED'
    if row['status'] in ('own_on', 'guest_off'): return row['owner_kind']
    return row['status']                                                   # k2_dead, no_body: must never run


def tally(census, flights, asked):
    """census: {address: row}; flights: {name: {address: calls}}; asked: the addresses every flight had to count.
    -> (functions that ran, faults); a function: calls, share of the calls and of the work (each flight weighs the same), flights"""
    faults, ran = [], {}
    for name, calls in flights.items():
        lost = asked - set(calls)
        if lost: faults.append('%s: %d addresses NOT COUNTED (nothing is known about them), first %s' % (name, len(lost), min(lost)))
        lines = lambda a: max(1, int(census[a]['lifted_lines'])) if a in census else 1
        all_calls = sum(calls.values()) or 1; all_work = sum(n * lines(a) for a, n in calls.items()) or 1
        for a, n in calls.items():
            if not n: continue
            f = ran.setdefault(a, dict(calls=0, call_share=0.0, work_share=0.0, flights=[])); f['calls'] += n; f['flights'].append(name)
            f['call_share'] += n / all_calls / len(flights); f['work_share'] += n * lines(a) / all_work / len(flights)
    for a in ran:
        k = kind_of(census[a]) if a in census else 'unknown'
        if k not in KINDS: faults.append('%s ran, but the census says %s' % (a, k))
        ran[a]['kind'] = k
    return ran, faults


def by(census, ran, key):
    """{key: {kind: [functions, lines, call share, work share]}}"""
    out = collections.defaultdict(lambda: collections.defaultdict(lambda: [0, 0, 0.0, 0.0]))
    for a, f in ran.items():
        cell = out[key(a)][f['kind']]; cell[0] += 1; cell[1] += int(census[a]['lifted_lines']); cell[2] += f['call_share']; cell[3] += f['work_share']
    return out


def sums_right(ran, census, table):
    """the table must hold every function that ran, once: functions, lines, 100 % of calls and work"""
    cells = [c for kinds in table.values() for c in kinds.values()]; bad = []
    if sum(c[0] for c in cells) != len(ran): bad.append('the table has %d functions, %d ran' % (sum(c[0] for c in cells), len(ran)))
    if sum(c[1] for c in cells) != sum(int(census[a]['lifted_lines']) for a in ran): bad.append('the lines of the table are not those of the functions that ran')
    for i, what in ((2, 'calls'), (3, 'work')):
        if abs(sum(c[i] for c in cells) - 1) > 1e-6: bad.append('the shares of %s make %.6f, not 1' % (what, sum(c[i] for c in cells)))
    return bad


def compare(counted, executed, rows):
    """calls.txt against gcov. counted: {address: calls}, executed: {address: calls of its translated body}, rows: addresses with a C++ row on -> {class: addresses}"""
    out = collections.defaultdict(set)
    for a in set(counted) | set(executed):
        c, g = counted.get(a, 0), executed.get(a, 0)
        if a in rows:
            if g: out['row on, but its translation ran too'].add(a)
        elif c and g: out['both'].add(a)
        elif c: out['only the counter'].add(a)
        elif g: out['only gcov'].add(a)
    return out


def write(path, head, rows):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\t'.join(head) + '\n'); f.writelines('\t'.join(str(x) for x in r) + '\n' for r in rows)


def passed_flights(folder):
    return {r['flight']: r for r in csv.DictReader(open(folder + '/flights.tsv', encoding='utf-8'), delimiter='\t')}


def under_rows(found, calls, lines):
    """translated bodies that ran although a C++ row is on there. found: rows of gcov_compare.tsv, calls: {flight: calls.txt}, lines: {address: lines}
    -> {address: [flights, calls of the row, calls of the translation, lines that ran at most, share of calls, share of work]}; the shares are the mean over the flights, as in tally"""
    total = {f: sum(c.values()) for f, c in calls.items()}; work = {f: sum(n * lines.get(a, 0) for a, n in c.items()) for f, c in calls.items()}; out = {}
    for r in found:
        if not r['class'].startswith('row on') or r['flight'] not in calls: continue
        x = out.setdefault(r['address'], [0, 0, 0, 0, 0.0, 0.0]); g = int(r['gcov_calls'])
        x[0] += 1; x[1] += int(r['counter_calls']); x[2] += g; x[3] = max(x[3], int(r['lines_ran'])); x[4] += g / total[r['flight']] / len(calls); x[5] += g * lines[r['address']] / work[r['flight']] / len(calls)
    return out


def tables(tree, gen_all, gen_built, folder, out, gcov_out='', gcov_flights=''):
    os.makedirs(out, exist_ok=True); verdicts = passed_flights(folder); asked = set(table_addresses(gen_built)); flights = {}
    for n in verdicts:
        p = folder + '/' + n + '/run/boot/calls.txt'
        if os.path.exists(p) and os.path.getsize(p): flights[n] = read_calls(p)
    lists = {n: open(folder + '/' + n + '/rows_list.txt').read() for n in flights}
    if len(set(lists.values())) != 1: raise SystemExit('the flights ran different rows: %s' % collections.Counter(len(t) for t in lists.values()))
    rows_list = out + '/rows_list.txt'; open(rows_list, 'w', newline='\n').write(next(iter(lists.values())))
    g = out + '/gen_links'; os.makedirs(g, exist_ok=True)
    for name, target in (('gen', gen_all), ('k2gen', gen_built)):
        if not os.path.exists(g + '/' + name): os.symlink(os.path.abspath(target), g + '/' + name)
    print(subprocess.run([sys.executable, '-B', HERE + '/census.py', tree, out, rows_list, g], check=True, capture_output=True, text=True).stdout.strip())
    used = [folder + '/' + n + '/run/boot/calls.txt' for n in flights]
    subprocess.run([sys.executable, '-B', HERE + '/hot.py', out + '/census.tsv', g] + used, check=True, capture_output=True, text=True)
    census = {r['addr']: r for r in csv.DictReader(open(out + '/census.tsv', encoding='utf-8'), delimiter='\t')}; sub = json.load(open(out + '/census.tsv.sub.json'))
    where, slots = bodies(gen_all); callers = collections.defaultdict(set)
    for a, names in slots.items():
        for t in names: callers[t].add(a)
    battle = {n: c for n, c in flights.items() if verdicts[n]['kind'] in ('mission', 'census')}
    ran, faults = tally(census, flights, asked); fight, more = tally(census, battle, asked); faults += [m for m in more if m not in faults]
    area = lambda a: sub.get(a, 'unassigned'); table = by(census, ran, area); table_fight = by(census, fight, area)
    for bad in sums_right(ran, census, table) + sums_right(fight, census, table_fight): faults.append(bad)
    order = sorted(table, key=lambda s: -sum(c[3] for c in table_fight.get(s, {}).values())); cell = lambda t, s, k: t.get(s, {}).get(k, [0, 0, 0.0, 0.0])
    write(out + '/by_subsystem.tsv', ['subsystem', 'kind', 'functions_ran', 'lines_ran', 'battle_calls_pct', 'battle_work_pct', 'compiled_functions', 'compiled_lines'],
          [[s, k, *cell(table, s, k)[:2], '%.4f' % (100 * cell(table_fight, s, k)[2]), '%.4f' % (100 * cell(table_fight, s, k)[3]),
            *(lambda all_: (len(all_), sum(int(census[a]['lifted_lines']) for a in all_)))([a for a, r in census.items() if kind_of(r) == k and area(a) == s])] for s in order for k in KINDS])
    def line(a, f):
        r = census[a]; who = sorted((c for c in callers.get(a, ()) if c in ran), key=lambda c: (-ran[c]['calls'], c))
        share = fight.get(a, dict(call_share=0, work_share=0))
        return [a, r['name'], area(a), f['calls'], r['lifted_lines'], len(f['flights']), '%.5f' % (100 * share['call_share']), '%.5f' % (100 * share['work_share']), r['owner_module'], r['owner_file'],
                ' '.join('%s:%s:%s' % (c, ran[c]['kind'], census[c]['name'] or '?') for c in who[:3]), ' '.join(f['flights'])]
    head = ['address', 'name', 'subsystem', 'calls', 'lines', 'flights', 'battle_calls_pct', 'battle_work_pct', 'module', 'file', 'callers_that_ran', 'in']
    hottest = lambda k: sorted((a for a, f in ran.items() if f['kind'] == k), key=lambda a: (-fight.get(a, {}).get('work_share', 0), -ran[a]['calls'], a))
    for k in KINDS: write(out + '/ran_%s.tsv' % k, head, [line(a, ran[a]) for a in hottest(k)])
    groups = by(census, {a: f for a, f in fight.items() if f['kind'] in ('machine', 'offsets', 'registers')}, lambda a: census[a]['owner_file'])
    rows = [[p, k, *c[:2], '%.5f' % (100 * c[2]), '%.5f' % (100 * c[3])] for p, kinds in groups.items() for k, c in kinds.items()]
    write(out + '/by_file.tsv', ['file', 'kind', 'functions_ran', 'lines_ran', 'battle_calls_pct', 'battle_work_pct'], sorted(rows, key=lambda r: -float(r[5])))
    total = [[k, sum(cell(table, s, k)[0] for s in table), sum(cell(table, s, k)[1] for s in table), sum(cell(table_fight, s, k)[2] for s in table), sum(cell(table_fight, s, k)[3] for s in table),
              sum(1 for r in census.values() if kind_of(r) == k), sum(int(r['lifted_lines']) for r in census.values() if kind_of(r) == k)] for k in KINDS]
    seen, fresh = set(), []
    for n in flights:                                                      # how much each flight still added: is the set of flights wide enough?
        new = {a for a, c in flights[n].items() if c} - seen; seen |= new; fresh.append([n, verdicts[n]['verdict'], len(new), sum(1 for a in new if ran[a]['kind'] == 'LIFTED'), sum(flights[n].values())])
    write(out + '/new_by_flight.tsv', ['flight', 'verdict', 'new_functions', 'new_lifted', 'calls'], fresh)
    with open(out + '/tables.md', 'w', encoding='utf-8', newline='\n') as f:
        f.write('%d flights counted (%s), %d of them battles; %d addresses counted in each.\n\n' % (len(flights), dict(collections.Counter(verdicts[n]['verdict'] for n in flights)), len(battle), len(next(iter(flights.values())))))
        f.write('| What runs there | Functions that ran | Lines | Battle calls | Battle work | All in the build | Lines |\n|---|---:|---:|---:|---:|---:|---:|\n')
        f.writelines('| %s | %d | %d | %.2f %% | %.2f %% | %d | %d |\n' % (r[0], r[1], r[2], 100 * r[3], 100 * r[4], r[5], r[6]) for r in total)
        f.write('\n| Subsystem | Battle work | ' + ' | '.join('%s: ran / lines / work' % k for k in KINDS[:5]) + ' |\n|---|---:|' + '---:|' * 5 + '\n')
        for s in order: f.write('| %s | %.2f %% | ' % (s, 100 * sum(c[3] for c in table_fight.get(s, {}).values())) + ' | '.join('%d / %d / %.3f %%' % (*cell(table, s, k)[:2], 100 * cell(table_fight, s, k)[3]) for k in KINDS[:5]) + ' |\n')
        if gcov_out:
            found = list(csv.DictReader(open(gcov_out + '/gcov_compare.tsv', encoding='utf-8'), delimiter='\t')); names = sorted({r['flight'] for r in found})
            size = {a: int(r['lifted_lines']) for a, r in census.items()}; read = {n: read_calls(gcov_flights + '/' + n + '/run/boot/calls.txt') for n in names}
            every = under_rows(found, read, size); battles = under_rows(found, {n: c for n, c in read.items() if n in battle}, size)
            f.write('\nTranslated bodies that ran under a C++ row that is on (gcov, %d flights; the shares over the %d battles of them):\n\n' % (len(names), sum(n in battle for n in names)))
            f.write('| Address | Name | Module | Counted as | Flights | Calls of the row | Calls of the translation | Lines | Ran at most | Battle calls | Battle work |\n|---|---|---|---|---:|---:|---:|---:|---:|---:|---:|\n')
            for a, x in sorted(every.items(), key=lambda i: -battles.get(i[0], [0] * 6)[5]):
                b = battles.get(a, [0] * 6); f.write('| %s | %s | %s | %s | %d | %d | %d | %d | %d | %.3f %% | %.3f %% |\n' % (a, census[a]['name'], census[a]['owner_module'], kind_of(census[a]), *x[:3], size[a], x[3], 100 * b[4], 100 * b[5]))
            f.write('\nTogether %d functions, %d lines, %.2f %% of the battle calls, %.2f %% of the battle work.\n' % (len(every), sum(size[a] for a in every), 100 * sum(b[4] for b in battles.values()), 100 * sum(b[5] for b in battles.values())))
    print(open(out + '/tables.md', encoding='utf-8').read()); print('\n'.join('FAULT ' + x for x in faults) or 'NO FAULTS'); return 1 if faults else 0


def gcov_of(note, data, work):
    """one object: {address: (calls, lines that can run, lines that ran)} of the translated bodies in it"""
    base = os.path.basename(note)[:-5]; d = work + '/' + base; os.makedirs(d, exist_ok=True)
    for ext, src in (('.gcno', note), ('.gcda', data)):
        if not os.path.exists(d + '/' + base + ext): os.symlink(os.path.abspath(src), d + '/' + base + ext)
    run = subprocess.run(['gcov', '--json-format', '--stdout', base + '.gcda'], cwd=d, capture_output=True, check=True)
    if run.stderr.strip(): raise SystemExit('gcov %s: %s' % (base, run.stderr.decode()[:300]))
    out = {}
    for doc in filter(None, run.stdout.split(b'\n')):
        for f in json.loads(doc)['files']:
            if os.path.basename(f['file']) != base + '.cpp': continue
            can, did = collections.defaultdict(set), collections.defaultdict(set)
            for l in f['lines']:
                n = l.get('function_name')
                if n: can[n].add(l['line_number']); l['count'] and did[n].add(l['line_number'])
            for x in f['functions']:
                m = re.fullmatch(r'_ZN3x3210f_([0-9A-F]{8})ERNS_3CpuE', x['name'])
                if m: out[m[1]] = (x['execution_count'], len(can[x['name']]), len(did[x['name']]))
    return out


def gcov(tree, gen, notes, folder, out):
    os.makedirs(out, exist_ok=True); where, _ = bodies(gen); rows, faults = [], []; objects = sorted(glob.glob(notes + '/g_[0-9]*.gcno'))
    for n in (n for n in sorted(os.listdir(folder)) if os.path.isdir(folder + '/' + n + '/gcda')):
        data = {os.path.basename(p)[:-5]: p for p in glob.glob(folder + '/' + n + '/gcda/**/*.gcda', recursive=True)}; name = lambda o: os.path.basename(o)[:-5]
        with ThreadPoolExecutor(48) as pool: parts = list(pool.map(lambda o: gcov_of(o, data[name(o)], out + '/work/' + n), [o for o in objects if name(o) in data]))
        run = {a: v for p in parts for a, v in p.items()}
        if len(run) != len(where): faults.append('%s: gcov knows %d of the %d bodies' % (n, len(run), len(where)))
        calls = read_calls(folder + '/' + n + '/run/boot/calls.txt'); on = {l.split()[0] for l in open(folder + '/' + n + '/rows_list.txt')}
        found = compare(calls, {a: v[0] for a, v in run.items()}, on); same = sum(1 for a in found['both'] if calls[a] == run[a][0]); ran = [a for a, v in run.items() if v[0]]
        print('%s: %d objects, %d without data; %d translated bodies ran by gcov, %d of the %d lines in them that can run; ' % (n, len(objects), sum(name(o) not in data for o in objects), len(ran), sum(run[a][2] for a in ran), sum(run[a][1] for a in ran))
              + ', '.join('%s %d' % (k, len(v)) for k, v in sorted(found.items())) + '; same number of calls in %d of %d' % (same, len(found['both'])))
        rows += [[n, a, k, calls.get(a, 'NOT COUNTED'), *run.get(a, ('no body', 0, 0))] for k, v in found.items() for a in v]
    write(out + '/gcov_compare.tsv', ['flight', 'address', 'class', 'counter_calls', 'gcov_calls', 'lines_can_run', 'lines_ran'], sorted(rows))
    print('\n'.join('FAULT ' + f for f in faults) or 'NO FAULTS'); return 1 if faults else 0


def selftest():
    row = lambda a, status, kind='-', lines=10: dict(addr=a, status=status, owner_kind=kind, lifted_lines=str(lines), name='')
    census = {r['addr']: r for r in (row('00000001', 'own_on', 'hand'), row('00000002', 'own_on', 'machine', 30), row('00000003', 'lifted_runs', 'lifted'), row('00000004', 'lifted_runs', 'lifted'), row('00000005', 'k2_dead'))}
    asked = set(census); flights = {'A': dict(zip(sorted(census), (10, 5, 1, 0, 0))), 'B': dict(zip(sorted(census), (0, 5, 0, 0, 0)))}
    ran, faults = tally(census, flights, asked); area = lambda a: 'x' if a < '00000003' else 'y'; table = by(census, ran, area)
    assert not faults and not sums_right(ran, census, table), (faults, table)
    assert set(ran) == {'00000001', '00000002', '00000003'} and ran['00000003']['kind'] == 'LIFTED' and ran['00000002']['flights'] == ['A', 'B']
    assert abs(ran['00000002']['call_share'] - (5 / 16 + 1) / 2) < 1e-9 and abs(ran['00000001']['work_share'] - 100 / 260 / 2) < 1e-9
    plants = {}
    short = {n: {a: c for a, c in f.items() if a != '00000003'} for n, f in flights.items()}
    plants['an address left out of count_calls.txt'] = any('NOT COUNTED' in x and '00000003' in x for x in tally(census, short, asked)[1])
    plants['a cut body that ran'] = any('00000005 ran' in x for x in tally(census, {'A': {**flights['A'], '00000005': 2}}, asked)[1])
    plants['an address the census does not know'] = any('unknown' in x for x in tally(census, {'A': {**flights['A'], '00000009': 2}}, asked)[1])
    wrong = by(census, {a: f for a, f in ran.items() if a != '00000002'}, area); plants['a function lost from the table'] = len(sums_right(ran, census, wrong)) == 4
    twice = by(census, ran, area); twice['y']['LIFTED'][1] += 10; plants['lines counted twice'] = len(sums_right(ran, census, twice)) == 1
    found = compare({'00000003': 1, '00000004': 0, '00000001': 9, '00000006': 2}, {'00000004': 3, '00000001': 1, '00000006': 2}, {'00000001'})
    plants['a call the counter missed'] = found['only gcov'] == {'00000004'} and found['only the counter'] == {'00000003'} and found['both'] == {'00000006'}
    plants['a translation that runs under a row'] = found['row on, but its translation ran too'] == {'00000001'}
    row = lambda k: {'flight': 'A', 'address': '00000001', 'class': k, 'counter_calls': '0', 'gcov_calls': '3', 'lines_ran': '4'}
    plants['translated work hidden by a row'] = under_rows([row('row on, but its translation ran too'), row('both')], {'A': {'00000001': 0, '00000002': 9}}, {'00000001': 10, '00000002': 10})['00000001'] == [1, 0, 3, 4, 3 / 9, 30 / 90]
    assert all(plants.values()), plants
    print('LINUX_COVERAGE SELFTEST PASS: %d planted errors caught (%s)' % (len(plants), ', '.join(plants)))


def main():
    a = sys.argv[1:]
    if a[:1] == ['--selftest']: return selftest()
    if a[:1] == ['count-list']:
        left = a[a.index('--leave-out') + 1] if '--leave-out' in a else None; all_ = [x for x in table_addresses(a[1]) if x != left]
        open(a[2], 'w', newline='\n').write('*\n' + '\n'.join(all_) + '\n'); print('%d addresses%s' % (len(all_), ', %s left out' % left if left else '')); return 0
    if a[:1] == ['tables']: return tables(*a[1:8])
    if a[:1] == ['gcov']: return gcov(*a[1:6])
    print(__doc__); return 2


if __name__ == '__main__':
    sys.exit(main())
