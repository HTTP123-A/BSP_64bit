"""fastlist.py BUILD [PREV] (on big, in ~/bsp_ci/agents/faultsim): the rows a FAST pre-flight must run (16.12 fault-sim agent 4, owner: the sim is the main gate,
one clear PASS/FAIL per build in ~30 min). Rows = (1) every row whose C++ object changed against the previous gated build PREV (object bytes differ / new object:
the adapters x32::FnT<..>::adapt<.., &ns::name> inside -> names -> addresses by `judge list`; header changes show up as changed objects), (2) every row that was
crash / diff / abi / died in gate_state.tsv (do the open findings still hold?), (3) impact: callers of changed rows (call graph, depth 2), (4) a critical set of ~450 rows (ever found, open, most captured, memory/containers, physics/AI/weapons/ships/missions); full sweep only at night.
If the oracle core, the judge objects or the coverage copies differ from PREV (core.a / o4fs / o_cov), or there is no PREV: every row (full sweep); LIGHT without FULL_OK = the critical set AND the
changed rows (20.12: LIGHT left the changed rows out, so the gate of B10.104b never judged the repaired 008145B0; the judge core says nothing about which game function changed).
Prints the list path and a one-line reason; writes out/gate_BUILD.lst."""
import os, sys, re, hashlib, random, subprocess, collections
H = os.path.expanduser('~/bsp_ci/agents/faultsim'); os.chdir(H); BUILD = sys.argv[1]; B = 'builds/' + BUILD
ST = 'out/gate_state.tsv'; state = {}
if os.path.exists(ST):
    for l in open(ST):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 3: state[p[0]] = p
_oth = [p for p in state.values() if len(p) > 3 and p[2] != BUILD and os.path.isdir('builds/' + p[2])]   # 16.12 agent 6: never compare a build with itself (a re-gated build): newest OTHER gated build
PREV = sys.argv[2] if len(sys.argv) > 2 and sys.argv[2] else (max(_oth, key=lambda p: p[3])[2] if _oth else None)
lst = subprocess.run([B + '/judge', 'list'], capture_output=True, text=True, errors='replace', env=dict(os.environ, ORA_SWITCHES=B + '/sw.ini')).stdout
rows = [l.split('\t') for l in lst.splitlines() if re.match(r'[0-9A-F]{8}\t', l)]; allva = [p[0] for p in rows]; byname = collections.defaultdict(list)
for p in rows: byname[p[2]].append(p[0])
def md5(p):
    try: return hashlib.md5(open(p, 'rb').read()).hexdigest()
    except OSError: return None
out = 'out/gate_%s.lst' % (BUILD[2:] if BUILD.startswith('g_') else BUILD)   # the name gate.py gives shard.sh
NOFULL = not os.environ.get('FULL_OK')   # owner 16.12 evening: no full sweep, not even at night (one thorough test only when the code is finished, on request: FULL_OK=1 / gate.py --full)
HERE = os.path.join(os.path.dirname(os.path.abspath(__file__)), '')   # out/sel_REV/: the files that this gate sent (helpers.py)
LIGHT = None
def full(why):
    global LIGHT
    if NOFULL: LIGHT = why; return
    open(out, 'w').write('\n'.join(allva) + '\n'); print(out, 'FULL', len(allva), why); sys.exit(0)
if not PREV or not os.path.isdir('builds/' + PREV): full('no previous gated build')
P = 'builds/' + PREV if PREV and os.path.isdir('builds/' + PREV) else None
cmd = lambda b: open(b + '/judge.cmd').read() if os.path.exists(b + '/judge.cmd') else ''
if P and cmd(B) != cmd(P) and not os.environ.get('FAST_FORCE'): full('judge objects / core differ from %s' % PREV)
cov = lambda b: sorted((f, md5(b + '/o_cov/' + f)) for f in os.listdir(b + '/o_cov')) if os.path.isdir(b + '/o_cov') else []
FNI = not os.environ.get('NOFNIDX')   # 16.12 agent 7: function-level change detection (fnidx.py); the coverage copies differ in EVERY build that changed anything (they hold the row list), so that test made every real build LIGHT: the change rows never ran
if not FNI and P and cov(B) != cov(P) and not os.environ.get('FAST_FORCE'): full('coverage copies differ from %s' % PREV)
changed = []
for f in (sorted(os.listdir(B + '/o')) if P else []):   # also when the judge itself changed (LIGHT): the objects of the game are compared with those of PREV
    if f.endswith('.o') and md5(B + '/o/' + f) != md5(P + '/o/' + f): changed.append(f)
names = set()
if FNI and P:
    fr = subprocess.run([sys.executable, HERE + 'fnidx.py', BUILD, PREV], capture_output=True, text=True, errors='replace'); sys.stderr.write(fr.stderr)
    names = {n.split('::')[-1] for n in fr.stdout.split('\n') if n}; changed = [x for x in changed]
for f in ([] if FNI else changed):
    nm = subprocess.run(['nm', '-C', B + '/o/' + f], capture_output=True, text=True, errors='replace').stdout
    names |= {m.split('::')[-1] for m in re.findall(r'x32::FnT<.+?>::adapt<\(x32::Conv\)\d+, &(.+?)>\(x32::Cpu&\)', nm)}
ch = {v for n in names for v in byname.get(n, [])}
# 25.12 (judge/wraps.py): a row of a "src" module is registered under a text, not under the name of its function, so the function names above never find it: every row of a module whose wrap object changed
_wm = {f[5:-2] for f in changed if f.startswith('wrap_')}
if _wm:
    import json; _mj = json.load(open(B + '/clean/modules.json', encoding='utf-8')); _wm = {_mj.get(n, {}).get('module', n) for n in _wm}
    ch |= {p[0] for p in rows if p[1] in _wm}
ALL = set(allva)
# (2) impact: rows that reach a changed row through the call graph (recipes.txt callees, depth IMPACT_DEPTH=2): the caller's result depends on the callee
callers = collections.defaultdict(set)
for l in open('recipes.txt', errors='replace'):
    p = l.split(' ')
    if len(p) >= 16 and p[0] == 'F' and p[14] != '-':
        for c in p[14].split(','):
            if c: callers['%08X' % int(c, 16)].add('%08X' % int(p[1], 16))
imp = set(); front = set(ch)
for _ in range(int(os.environ.get('IMPACT_DEPTH', '2'))):
    front = {c for v in front for c in callers.get(v, ())} - ch - imp; imp |= front
imp &= ALL
if len(imp) > int(os.environ.get('IMPACT_MAX', '3000')):   # a change in a function everybody calls: keep the nearest callers only (depth 1)
    imp = {c for v in ch for c in callers.get(v, ())} & ALL
# (3) the critical set (~CRIT=450 rows, always): rows that ever found something (state: crash/diff/abi/died, open baseline), the most captured rows of the flights,
# memory / allocation / container code, and the five subsystems the owner names (physics, AI, weapons, ships, missions)
mod = {p[0]: p[1] for p in rows}; CRIT = int(os.environ.get('CRIT', '450')); crit = []
def add(vs, why, cap):
    n = 0
    for v in vs:
        if v in ALL and v not in ch and v not in imp and v not in {x for x, _ in crit}: crit.append((v, why)); n += 1
        if n >= cap or len(crit) >= CRIT: break
ever = sorted(v for v, p in state.items() if p[1] in ('crash', 'diff', 'abi', 'died'))
ob = [l.split('\t')[0] for l in open(HERE + 'open_baseline.tsv') if l[:1] != '#'] if os.path.exists(HERE + 'open_baseline.tsv') else []
capn = collections.Counter()
for d in os.listdir('ingest') if os.path.isdir('ingest') else []:
    f = 'ingest/%s/cases.tsv' % d
    if os.path.exists(f):
        for l in open(f, errors='replace'):
            p = l.split('\t')
            if len(p) > 3 and p[1] == 'cap': capn[p[3].strip()] += 1
random.seed(BUILD)
mem = [v for v in allva if re.search(r'memory|alloc|container|library|heap|pool|strings', mod.get(v, ''))]; random.shuffle(mem)
sub = {k: [v for v in allva if re.search(k, mod.get(v, ''))] for k in ('physics', r'\bai|_ai|ai_', 'weapon|gun|missile|torpedo', 'ship', 'mission')}
[random.shuffle(x) for x in sub.values()]
hot = [l.split('\t')[0] for l in open(HERE + 'hot_rows.tsv') if l[:1] != '#'] if os.path.exists(HERE + 'hot_rows.tsv') else []   # 17.12 agent 8: the most-called rows of the flights (hot path), always
if os.environ.get('GATE_SEL') == 'changed' and P:   # 21.12 owner: by default only the rows that changed against the INSTALLED package (+ callers, suspicious, smoke); select_changed.py
    sys.path.insert(0, HERE); import select_changed as _sc
    ever_ = sorted(v for v, p in state.items() if p[1] in ('crash', 'diff', 'abi', 'died'))
    S = _sc.selection(allva, ch, imp, ever_ + ob, hot, int(os.environ.get('SMOKE', _sc.SMOKE)))
    if os.environ.get('GATE_ONLY'): S = _sc.only(S)   # gate.py --select diff
    NL = int(os.environ.get('FAST_NLOW', '12'))
    L = sorted(v for v, w in S.items() if w != 'impact') + ['%s@%d' % (v, NL) for v, w in sorted(S.items()) if w == 'impact']
    open(out, 'w').write('\n'.join(L) + '\n'); open(out[:-4] + '.sel', 'w').write(''.join('%s\t%s\n' % x for x in sorted(S.items())))
    c_ = collections.Counter(S.values())
    print(out, 'CHANGED', len(L), 'rows vs the installed %s: %d changed (%d objects), %d impact at %d cases, %d suspicious, %d smoke%s' % (PREV, c_['changed'], len(changed), c_['impact'], NL, c_['suspicious'], c_['smoke'], ' (judge objects / core differ: %s)' % LIGHT if LIGHT else '')); sys.exit(0)
elif os.environ.get('GATE_SEL') == 'changed': sys.stderr.write('select changed: no installed judge build to compare with (%s): the FAST list instead\n' % PREV)
CRIT += min(len(hot), int(os.environ.get('HOT', '300'))); add(hot, 'hot path', int(os.environ.get('HOT', '300')))
add(ever, 'ever found', 150); add(random.sample(ob, len(ob)), 'open baseline', 60); add([v for v, _ in capn.most_common()], 'most captured', 80); add(mem, 'memory/containers', 60)
for k, vs in sub.items(): add(vs, 'subsystem ' + k.split('|')[0].strip('\\b_'), 25)
cs = {v for v, _ in crit}
# 17.12 faultsim (owner: gate <= 15 min): a budget of FAST_MAX row units (a row at the full case count = 1, an impact row at FAST_NLOW cases = 0.4).
# Critical rows always run in full; changed rows in full while they fit (a mass change, e.g. a header every K3 caller inlines, is sampled by BUILD seed);
# changed rows that did not fit go to out/gate_deferred.lst and run first in the next gates (nothing is dropped); impact rows run with FAST_NLOW cases.
MAXR = int(os.environ.get('FAST_MAX', '4500')); NLOW = int(os.environ.get('FAST_NLOW', '12')); DEF = 'out/gate_deferred.lst'
carried = [l.strip() for l in open(DEF)] if os.path.exists(DEF) else []
carried = [v for v in dict.fromkeys(carried) if v in ALL and v not in cs and v not in ch]
def pick(critical, changed, carried, most, seed):   # -> (rows in full, rows for the next gate). The rows THIS build changed come first; what earlier gates left over fills the rest (20.12: the 5130 left over came first and took every place)
    rows_, rest, left = set(critical), [], most - len(critical)
    for group in (sorted(set(changed) - rows_), [v for v in carried if v not in changed and v not in critical]):
        g = list(group)
        if len(g) > left: random.Random(seed + str(len(g))).shuffle(g)
        take = g[:max(left, 0)]; rest += g[len(take):]; rows_ |= set(take); left -= len(take)
    return rows_, rest, left
full_rows, later, room = pick(cs, ch, carried, MAXR, BUILD)
low = sorted(imp - full_rows); nlow = int(max(room, 0) / 0.4)
if len(low) > nlow: random.Random(BUILD + 'imp').shuffle(low); low = sorted(low[:nlow])
open(DEF, 'w').write(''.join(v + '\n' for v in dict.fromkeys(later)))
L = sorted(full_rows) + ['%s@%d' % (v, NLOW) for v in low]; open(out, 'w').write('\n'.join(L) + '\n')
sys.stderr.write('fastlist budget: %d full (%d critical, %d changed+carried), %d impact at %d cases, %d deferred to the next gate\n' % (len(full_rows), len(cs), len(full_rows) - len(cs), len(low), NLOW, len(later)))
why = collections.Counter(w for _, w in crit)
open(out[:-4] + '.sel', 'w').write(''.join('%s\tchanged\n' % v for v in sorted(ch)) + ''.join('%s\timpact\n' % v for v in sorted(imp)) + ''.join('%s\t%s\n' % x for x in crit))
print(out, 'LIGHT (%s)' % LIGHT if LIGHT else 'FAST', len(L), 'rows (%d deferred, %d impact at %d cases): %d changed (%d objects vs %s), %d impact (callers, depth %s), %d critical (%s)' % (len(later), len(low), NLOW, len(ch), len(changed), PREV, len(imp), os.environ.get('IMPACT_DEPTH', '2'), len(cs), ', '.join('%s %d' % kv for kv in why.items())))
