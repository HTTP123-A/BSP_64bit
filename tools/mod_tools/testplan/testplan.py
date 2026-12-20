"""testplan: fewest test runs that still find the most bugs (coordinator / user 11/12: "optimize cái test matrix / test cube").

Shared by campaign_matrix (scenarios\\campaign_matrix.ps1) and batchsmoke (tools\\batchsmoke\\batchsmoke.py):

1. covering arrays   covering(factors, t=2, t3=[...])   greedy (AETG-style, deterministic) set of cases that covers every
                     pair of factor values (and every triple of the factors named in t3) instead of the Cartesian product
2. group testing     pack(items, p)     risk-sized groups (expected bugs per group ~ ln 2: Xanh big, Do small)
                     split(items, p)    a FAILed group -> two halves of equal risk mass; both halves are tested, so several
                                        culprits are decoded at once (adaptive binary splitting)
3. value order       order(cases)       (failure probability x new tuples) / minutes, cases with nothing new are dropped
4. signatures        signature(text)    crash address / exit code / white-rect kind -> a stable key; bucket(sig) groups
                     duplicates; KNOWN buckets (heap A9ECB8 / ntdll heap / HEAPCHECK BAD ...) are never bisected again
5. report            report()           cases run, unique bugs, cases saved against the full product

CLI
  python -I tools\\testplan\\testplan.py matrix [--machines main,lap,lg] [--seeds 11,13,17] [--builds allon] [--t3 mission,unit]
         [--out analysis\\campaign_matrix\\<run>\\plan.json]        -> cases per machine as campaign_matrix -Cases strings
  python -I tools\\testplan\\testplan.py sig <report.md | log> ...  -> signature + bucket of each crash / FAIL in the files
  python -I tools\\testplan\\testplan.py report [--run 20261211]     -> runs, unique bugs, saved runs
  python -I tools\\testplan\\testplan.py selftest
"""
import argparse, glob, itertools, json, math, os, random, re, sys

MOD = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
BUCKETS = os.path.join(MOD, 'analysis', 'risk', 'buckets.json')

# ------------------------------------------------------------------ 1. covering arrays
def _tuples(names, t, t3, single=()):
    """the factor-index combinations to cover: every pair (t=2) + the named triples; factors in `single` only need each
    value once (their pairs are left out: e.g. mission, when side x unit is what matters)"""
    idx = {n: i for i, n in enumerate(names)}
    sk = {idx[n] for n in single if n in idx}
    combos = [c for c in itertools.combinations(range(len(names)), t) if not (set(c) & sk)]
    combos += [(i,) for i in sorted(sk)]
    for tri in t3 or []:
        c = tuple(sorted(idx[n] for n in tri))
        if len(c) == 3 and c not in combos:
            combos.append(c)
    return combos


def covering(factors, t=2, t3=None, allowed=None, weight=None, done=(), candidates=40, rng_seed=1, single=(), balance=()):
    """factors: [(name, [values])]. allowed(case dict) -> bool (constraints; called on full cases). weight(name, value)
    -> risk weight (ties go to the riskier value). done: cases already run (their tuples count as covered).
    -> list of case dicts covering every t-tuple of values (that the constraints allow)."""
    names = [n for n, _ in factors]
    vals = [list(v) for _, v in factors]
    combos = _tuples(names, t, t3, single)
    bal = {names.index(n) for n in balance if n in names}
    load = {}
    allowed = allowed or (lambda c: True)
    weight = weight or (lambda n, v: 1.0)
    unc = set()
    for c in combos:
        for vs in itertools.product(*[range(len(vals[i])) for i in c]):
            unc.add((c, vs))
    # drop tuples no allowed case can contain (cheap check: try to complete them greedily)
    rng = random.Random(rng_seed)

    def key(case):
        return {names[i]: vals[i][case[i]] for i in range(len(names))}

    def covers(case):
        return {(c, tuple(case[i] for i in c)) for c in combos}

    for d in done:
        try:
            unc -= covers([vals[i].index(d[names[i]]) for i in range(len(names))])
        except (KeyError, ValueError):
            pass
    out = []
    dead = set()
    while unc - dead:
        best, best_new = None, set()
        for _ in range(candidates):
            # start from one uncovered tuple (so every candidate makes progress), fill the rest greedily
            c0, v0 = rng.choice(sorted(unc - dead))
            case = [None] * len(names)
            for i, v in zip(c0, v0):
                case[i] = v
            order = [i for i in range(len(names)) if case[i] is None]
            rng.shuffle(order)
            for i in order:
                bestv, bs = None, -1.0
                for v in range(len(vals[i])):
                    case[i] = v
                    if not allowed({names[j]: vals[j][case[j]] for j in range(len(names)) if case[j] is not None}):
                        continue   # constraints are checked on the partial case (allowed() must accept missing keys)
                    s = sum(1 for c in combos if i in c and all(case[j] is not None for j in c)
                            and (c, tuple(case[j] for j in c)) in unc) + 1e-3 * weight(names[i], vals[i][v])
                    if i in bal:   # load balance (machines): among equal choices take the least used value
                        s -= 0.5 * load.get((i, v), 0) / (1 + len(out))
                    if s > bs:
                        bestv, bs = v, s
                case[i] = bestv
            if not allowed(key(case)):
                continue
            new = covers(case) & unc
            if len(new) > len(best_new):
                best, best_new = case, new
        if best is None:   # nothing allowed starts from these tuples: mark one dead so the loop ends
            dead.add(sorted(unc - dead)[0])
            continue
        unc -= best_new
        for i in bal:
            load[(i, best[i])] = load.get((i, best[i]), 0) + 1
        out.append(key(best))
    return out


# ------------------------------------------------------------------ 2. group testing
P_CLASS = {'xanh': 0.02, 'vang': 0.08, 'do': 0.25}   # prior bug probability per site by risk class (risk.tsv)


def calibrate(batches_dir=os.path.join(MOD, 'analysis', 'risk', 'batches'), min_graded=20):
    """coordinator 11/12: once ~20 top-level batches are graded, the per-class site probability comes from the data:
    p = (culprit sites + 1) / (sites tested + 1 / prior)  (a prior worth one bug). KNOWN / HEAP results count as clean
    for the batch's own sites (the bug is elsewhere). Updates P_CLASS in place; -> {class: (p, graded, sites, bugs)}"""
    st = {}
    for f in glob.glob(os.path.join(batches_dir, '*.json')):
        d = json.load(open(f))
        n = d['name'].lower()
        cls = 'xanh' if 'xanh' in n else 'vang' if 'vang' in n else 'do' if '_do_' in n else None
        if not cls or d['status'] in ('queued', 'INFRA', 'WITHDRAWN', 'HOLD_SSIM'):
            continue
        e = st.setdefault(cls, {'graded': 0, 'sites': 0, 'bugs': 0})
        if not d.get('parent'):
            e['graded'] += 1
            e['sites'] += len(d['sites'])
        if d['status'] == 'FAIL' and len(d['sites']) == 1:
            e['bugs'] += 1
    out = {}
    for cls, e in st.items():
        if e['graded'] >= min_graded:
            P_CLASS[cls] = (e['bugs'] + 1) / (e['sites'] + 1 / P_CLASS[cls])
        out[cls] = (round(P_CLASS[cls], 4), e['graded'], e['sites'], e['bugs'])
    return out


def p_of(cls):
    return P_CLASS.get(str(cls).strip().lower().replace('đ', 'd'), 0.08)


def pack(items, p, target=math.log(2), cap=64):
    """items -> groups whose expected number of bugs is ~ln 2 (a group then FAILs about half the time: the most
    information per run); riskiest items first so the Do sites end up in small groups. p: item -> probability."""
    groups, cur, mass = [], [], 0.0
    for it in sorted(items, key=lambda x: -p(x)):
        q = p(it)
        if cur and (mass + q > target or len(cur) >= cap):
            groups.append(cur)
            cur, mass = [], 0.0
        cur.append(it)
        mass += q
    if cur:
        groups.append(cur)
    return groups


def split(items, p):
    """a FAILed group -> two halves of equal risk mass (not equal count): the riskier half is small, so the likely culprit
    is isolated in fewer rounds. Both halves are tested (in parallel): several culprits are decoded together."""
    its = sorted(items, key=lambda x: -p(x))
    tot = sum(p(x) for x in its)
    a, m = [], 0.0
    for x in its:
        if a and m + p(x) / 2 > tot / 2:
            break
        a.append(x)
        m += p(x)
    b = [x for x in its if x not in a]
    if not b:   # one item carries all the mass: split by count
        h = max(1, len(its) // 2)
        a, b = its[:h], its[h:]
    return a, b


def after_split(parent_items, a_verdict, b_verdict):
    """the decode rule for a FAILed parent whose halves came back. -> (action, note)"""
    if a_verdict == 'FAIL' or b_verdict == 'FAIL':
        return 'continue', 'culprit(s) in the FAILed half(s)'
    if a_verdict == 'PASS' and b_verdict == 'PASS':
        # parent failed, both halves clean: an interaction of sites in different halves, or a flaky FAIL
        return 'retest_parent', 'both halves clean: interaction or flaky, retest the parent once'
    return 'wait', ''


# ------------------------------------------------------------------ 3. value order
def order(cases, pfail, minutes, covered=()):
    """cases: [dict]; pfail(case) -> probability; minutes(case) -> run time. Greedy: highest
    (pfail x new tuples) / minutes first; a case that adds no new pair is dropped."""
    seen = set(covered)

    def tuples(c):
        ks = sorted(c)
        return {(a, c[a], b, c[b]) for a, b in itertools.combinations(ks, 2)}

    left, out = list(cases), []
    while left:
        sc = [(pfail(c) * len(tuples(c) - seen) / max(0.1, minutes(c)), i) for i, c in enumerate(left)]
        s, i = max(sc)
        c = left.pop(i)
        if not tuples(c) - seen:
            continue
        seen |= tuples(c)
        out.append(c)
    return out


# ------------------------------------------------------------------ 4. signatures and buckets
KNOWN = [   # (bucket, regex, owner, bisect?)
    ('heap-A9ECB8', r'bsp_hybrid\.exe\+69ECB8|exe\+69ECB8', 'L heap (lockit node overwritten)', False),
    ('heap-ntdll-exit', r'ntdll\.dll\+9348A|KERNEL32\.DLL\+3253B|KERNEL32\+3253B', 'L heap (exit walk of a damaged block)', False),
    ('heap-check', r'HEAPCHECK BAD', 'L heap (heapcheck)', False),
    ('heap-failfast', r'C0000374', 'L heap (fail-fast)', False),
    ('allon-boot-A697FC', r'00A697FC', 'L game_allon startup crash', False),
    ('quit-race-anim64', r'at (bsp_ultra\.dll\+8D1C2[0-9A-F]|bsp_hybrid\.exe\+475BA3)', 'L anim64 JobB teardown race at quit', False),
]


def signature(text):
    """-> list of signatures found in a report / log: crash site (module+offset, offset rounded to 16), exit code,
    white-rect kind, game gone. Same bug, same key."""
    sigs = []
    for m in re.finditer(r'CRASH (?:AV|UNHANDLED)?[^\n]*? at ([\w.]+\+[0-9A-Fa-f]+|[0-9A-Fa-f]{8})', text):
        a = m.group(1)
        mm = re.match(r'([\w.]+)\+([0-9A-Fa-f]+)', a)
        sigs.append(f'crash:{mm.group(1).lower()}+{int(mm.group(2), 16) & ~0xF:X}' if mm else f'crash:{a.upper()}')
    for m in re.finditer(r'exception[^\n]*?code (C0000\w+) at ([0-9A-F]{8})', text):
        sigs.append(f'exc:{m.group(1)}@{m.group(2)}')
    for m in re.finditer(r'game exited, exit code \d+ \((0x[0-9A-F]+)\)', text):
        if m.group(1) not in ('0x00000000',):
            sigs.append(f'exit:{m.group(1)}')
    if re.search(r'white-rect guard: event [0-9]|COMP r7\.whiterect .*bad=[1-9]', text):
        sigs.append('white:big')
    if re.search(r'HEAPCHECK BAD', text):
        sigs.append('heapcheck:bad')
    for m in re.finditer(r'COMP (\S+) mode=\S+ .*bad=[1-9]', text):
        sigs.append(f'compbad:{m.group(1)}')
    return sorted(set(sigs))


def known_bucket(text):
    for name, rx, owner, bis in KNOWN:
        if re.search(rx, text):
            return name, owner, bis
    return None


def bucket(sig_list, report, text=''):
    """record the signatures of one failing run in analysis\\risk\\buckets.json -> [(bucket, new?, bisect?)]"""
    db = json.load(open(BUCKETS)) if os.path.exists(BUCKETS) else {}
    kb = known_bucket(text)
    out = []
    for s in sig_list or ['unknown']:
        name = kb[0] if kb else s
        e = db.setdefault(name, {'owner': kb[1] if kb else '', 'bisect': kb[2] if kb else True, 'sigs': [], 'reports': []})
        new = not e['reports']
        if s not in e['sigs']:
            e['sigs'].append(s)
        if report not in e['reports']:
            e['reports'].append(report)
        out.append((name, new, e['bisect']))
    os.makedirs(os.path.dirname(BUCKETS), exist_ok=True)
    json.dump(db, open(BUCKETS, 'w'), indent=1)
    return out


# ------------------------------------------------------------------ campaign matrix factors
MISSIONS = {   # id -> side (missiontree.lua id -> scene)
    'USN01': 'USN', 'USN06': 'USN', 'USN07': 'USN', 'USN09': 'USN', 'USN15': 'USN', 'USN21': 'USN',
    'IJN02': 'IJN', 'IJN04': 'IJN', 'IJN10': 'IJN', 'IJN16': 'IJN', 'IJN18': 'IJN', 'IJN26': 'IJN'}
UNITS = ['def', 'jet', 'ddg', 'ship', 'plane']
JET = {'USN01': 1004, 'IJN02': 887}            # user's example: Su-25 at Pearl
JET_ROT = [1024, 1027, 1025, 1028, 1004]          # F-15, F-16, F-14, Su-30, Su-25 (Kh-55)
SHIP = [984, 985, 982]                            # Iowa 1984, Oliver Hazard Perry, Kirov
PLANE = {'USN': [905, 924, 926], 'IJN': [907, 910, 922]}   # P-63, P-61, PBJ-1H / Ki-44, Ki-45, Ki-102
MINUTES = {'def': 4.0, 'jet': 5.0, 'ddg': 4.5, 'ship': 4.5, 'plane': 5.0}
P_UNIT = {'def': 0.05, 'jet': 0.25, 'ddg': 0.3, 'ship': 0.3, 'plane': 0.15}   # spawned / launched units break more


def unit_token(m, u, k):
    if u == 'def':
        return 'def'
    if u == 'jet':
        return f'jet={JET.get(m, JET_ROT[k % len(JET_ROT)])}'
    if u == 'ddg':
        return 'ddg'
    if u == 'ship':
        return f'ship={SHIP[k % len(SHIP)]}'
    return f'plane={PLANE[MISSIONS[m]][k % 3]}'


def plan_matrix(machines, seeds, builds, t3, units=UNITS, missions=None, mission_pairs=False):
    """mission_pairs=False (default): every mission at least once, pairs taken over SIDE (USN/IJN) x unit x machine x
    seed x build (a unit type breaking in one mission of a side is what we look for; all 12 x 5 mission x unit pairs
    would be 60 runs). True: mission x everything pairwise."""
    missions = missions or list(MISSIONS)
    sides = sorted({MISSIONS[m] for m in missions})
    factors = [('mission', missions), ('side', sides), ('unit', units), ('machine', machines), ('seed', seeds), ('build', builds)]
    factors = [(n, v) for n, v in factors if len(v) > 0]
    if mission_pairs:
        factors = [f for f in factors if f[0] != 'side']
    # MUST cases first (the user's own example: Su-25 at Pearl); the covering array only adds what they leave uncovered
    must = [dict(mission='USN01', side='USN', unit='jet', machine=machines[0], seed=seeds[0], build=builds[0])]         if 'USN01' in missions and 'jet' in units else []
    must = [{k: v for k, v in c.items() if k in dict(factors)} for c in must]
    cases = must + covering(factors, t=2, t3=t3, single=() if mission_pairs else ('mission',), balance=('machine', 'mission'), done=must,
                     allowed=lambda c: 'side' not in c or 'mission' not in c or MISSIONS[c['mission']] == c['side'],
                     weight=lambda n, v: P_UNIT.get(v, 0.1) if n == 'unit' else 0.0)
    for c in cases:
        c.pop('side', None)
    for k, c in enumerate(cases):
        c['token'] = f"{c['mission']}:{unit_token(c['mission'], c['unit'], k)}" + (f":s{c['seed']}" if 'seed' in c else '')
    cases = order(cases, pfail=lambda c: P_UNIT.get(c['unit'], 0.1), minutes=lambda c: MINUTES.get(c['unit'], 5))
    full = 1
    for n, v in factors:
        full *= len(v) if n != 'side' else 1
    per = {}
    for c in cases:
        per.setdefault((c.get('machine', 'any'), c.get('build', '')), []).append(c['token'])
    return {'factors': dict(factors), 't3': t3, 'cases': cases, 'n_cases': len(cases), 'full_product': full,
            'saved': full - len(cases), 'by_machine': {f'{m}|{b}': ','.join(v) for (m, b), v in per.items()},
            'minutes': round(sum(MINUTES.get(c['unit'], 5) for c in cases), 1)}


# ------------------------------------------------------------------ pipeline specs from a plan
PIPE_MACHINE = {'main': ('main', None), 'lap': ('laptop', 'amd'), 'lg': ('lggram', 'intel')}


def specs(plan_path, src, run, prio=20, hold=True):
    """one campaign_matrix spec per machine of a plan -> pipeline/_hold_autotest (hold) or inbox"""
    pl = json.load(open(plan_path))
    out = []
    for key, cases in pl['by_machine'].items():
        m, _b = key.split('|')
        mch, gpu = PIPE_MACHINE[m]
        n = len(cases.split(','))
        pkg = f'CM_{run}_{m}'.upper()
        s = {'package': pkg, 'owner': 'auto-test', 'machines': [mch], 'main': mch == 'main', 'priority': prio, 'host_log': True,
             'game_dir': {'src': src, 'dest': 'hybrid_game', 'exe': 'bsp_hybrid.exe', 'exclude': ['profiles', 'unlocked.json', 'killcount.json', '_auto'],
                          'script': 'analysis/automation/scenarios/campaign_matrix.ps1',
                          'args': f'-Run {run} -Cases {cases} -Seconds 150 -Shots 3', 'timeout_min': n * 6 + 15, 'sync_timeout_min': 240},
             'pass': {'must': ['CMATRIX done'], 'must_not': ['DLL mismatch'], 'checks': ['cm_cases>=1', 'cm_pass>=1', 'cm_fail==0', 'cm_infra==0']},
             '_note': f'testplan pairwise matrix {run}: {n} of {pl["n_cases"]} cases (full product {pl["full_product"]}) on {m}; {plan_path}'}
        if gpu:
            s['needs_gpu_vendor'] = gpu
        d = os.path.join(MOD, 'pipeline', '_hold_autotest' if hold else 'inbox')
        fn = os.path.join(d, pkg.lower() + '.json')
        json.dump(s, open(fn, 'w'), indent=1)
        out.append(fn)
    return out


# ------------------------------------------------------------------ 5. report
def report(run):
    root = os.path.join(MOD, 'analysis', 'campaign_matrix', run)
    cs = [json.load(open(f, encoding='utf-8-sig')) for f in glob.glob(os.path.join(root, 'cases', '*.json'))]
    plan = json.load(open(os.path.join(root, 'plan.json'))) if os.path.exists(os.path.join(root, 'plan.json')) else {}
    sigs = {}
    for c in cs:
        if c['verdict'] in ('FAIL', 'INFRA'):
            t = '\n'.join((c.get('crash') or []) + (c.get('comp_bad') or []) + (c.get('white') or []) + [c.get('reason') or ''])
            for s in signature(t) or [f"{c['verdict'].lower()}:{(c.get('reason') or '')[:40]}"]:
                kb = known_bucket(t)
                sigs.setdefault(kb[0] if kb else s, []).append(f"{c['mission']}:{c['unit']}@{c.get('machine')}")
    b = json.load(open(BUCKETS)) if os.path.exists(BUCKETS) else {}
    print(f'run {run}: {len(cs)} cases run, {sum(c["verdict"] == "PASS" for c in cs)} PASS, '
          f'{len(sigs)} unique failure signatures; plan {plan.get("n_cases", "?")} cases vs full product '
          f'{plan.get("full_product", "?")} (saved {plan.get("saved", "?")})')
    for s, where in sorted(sigs.items()):
        print(f'  {s:<34} x{len(where)}  {", ".join(where[:5])}')
    print(f'buckets.json: {len(b)} buckets ({sum(1 for e in b.values() if not e.get("bisect", True))} known, not bisected)')


# ------------------------------------------------------------------ self test
def selftest():
    f = [('a', [0, 1, 2]), ('b', [0, 1, 2]), ('c', [0, 1]), ('d', [0, 1]), ('e', [0, 1, 2])]
    cs = covering(f)
    need = set()
    for (n1, v1), (n2, v2) in itertools.combinations(f, 2):
        for x in v1:
            for y in v2:
                need.add((n1, x, n2, y))
    got = {(n1, c[n1], n2, c[n2]) for c in cs for (n1, _), (n2, _) in itertools.combinations(f, 2)}
    assert need <= got, 'pairwise not complete'
    full = 3 * 3 * 2 * 2 * 3
    assert len(cs) < full // 4, (len(cs), full)
    # triples
    c3 = covering(f, t3=[('a', 'b', 'e')])
    got3 = {(c['a'], c['b'], c['e']) for c in c3}
    assert len(got3) == 27, len(got3)
    # group testing: risk-sized packs, equal-mass split
    p = {i: (0.25 if i < 3 else 0.02) for i in range(40)}.get
    g = pack(range(40), p)
    assert all(sum(p(x) for x in gr) <= math.log(2) + 0.25 for gr in g), g
    a, b = split(list(range(10)), p)
    assert set(a) | set(b) == set(range(10)) and a and b
    # signatures
    t = '[1] CRASH AV thread 1 at bsp_hybrid.exe+69ECB8 (read 501502F9) build B91336FC'
    assert signature(t) == ['crash:bsp_hybrid.exe+69ECB0'], signature(t)
    assert known_bucket(t)[0] == 'heap-A9ECB8'
    assert known_bucket('crash: unhandled filter wrapped') is None
    pl = plan_matrix(['main', 'lap', 'lg'], [11, 13, 17], ['allon'], [])
    assert pl['n_cases'] < pl['full_product']
    assert {c['mission'] for c in pl['cases']} == set(MISSIONS), 'a mission is missing'
    pairs = {(MISSIONS[c['mission']], c['unit']) for c in pl['cases']}
    assert len(pairs) == 2 * len(UNITS), pairs
    print(f'selftest ok: pairwise {len(cs)} of {full}, t3 {len(c3)}, packs {[len(x) for x in g]}, '
          f'matrix {pl["n_cases"]} of {pl["full_product"]} ({pl["minutes"]} min)')


def main():
    ap = argparse.ArgumentParser()
    sp = ap.add_subparsers(dest='cmd', required=True)
    m = sp.add_parser('matrix')
    m.add_argument('--machines', default='main,lap,lg')
    m.add_argument('--seeds', default='11,13,17')
    m.add_argument('--builds', default='allon')
    m.add_argument('--units', default=','.join(UNITS))
    m.add_argument('--missions', default='')
    m.add_argument('--t3', default='', help='factor triples at strength 3, e.g. "mission,unit,machine;unit,machine,build"')
    m.add_argument('--mission-pairs', action='store_true', help='mission x every factor pairwise (bigger)')
    m.add_argument('--out', default='')
    s = sp.add_parser('sig')
    s.add_argument('files', nargs='+')
    r = sp.add_parser('report')
    r.add_argument('--run', default='20261211')
    sp.add_parser('selftest')
    q = sp.add_parser('specs')
    q.add_argument('--plan', required=True)
    q.add_argument('--src', required=True)
    q.add_argument('--run', required=True)
    q.add_argument('--queue', action='store_true', help='inbox instead of pipeline/_hold_autotest')
    a = ap.parse_args()
    if a.cmd == 'selftest':
        return selftest()
    if a.cmd == 'specs':
        for fn in specs(a.plan, a.src, a.run, hold=not a.queue):
            print('spec ->', fn)
        return
    if a.cmd == 'report':
        return report(a.run)
    if a.cmd == 'sig':
        for fn in a.files:
            t = open(fn, encoding='utf-8', errors='replace').read()
            kb = known_bucket(t)
            print(f'{fn}: {signature(t)}  bucket {kb[0] + " (" + kb[1] + ", no bisect)" if kb else "new"}')
        return
    sl = lambda x: [v for v in x.split(',') if v]
    t3 = [tuple(x.split(',')) for x in a.t3.split(';') if x]
    pl = plan_matrix(sl(a.machines), [int(x) for x in sl(a.seeds)], sl(a.builds), t3, sl(a.units), sl(a.missions) or None, a.mission_pairs)
    print(f"{pl['n_cases']} cases cover every pair (+{len(t3)} triples) of {pl['factors']}; full product {pl['full_product']}, "
          f"saved {pl['saved']}; ~{pl['minutes']} min of game time")
    for k, v in pl['by_machine'].items():
        print(f'  {k}: {len(v.split(","))} cases  -Cases {v}')
    if a.out:
        os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
        json.dump(pl, open(a.out, 'w'), indent=1)
        print('plan ->', a.out)


if __name__ == '__main__':
    main()
