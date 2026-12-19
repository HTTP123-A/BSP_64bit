"""plan.py OUTDIR ROWTIMES HOST:THREADS,.. : cuts out/TAG/all.lst into work chunks (16.12 agent 7, fault-sim speed).
Before: chunks of 60-400 rows, one after the other per host, 14 workers per chunk: every chunk waited for its slowest row (one row takes 38 s, the median 0.2 s) -> 8x idle.
Now: the HEAVY rows (by the time they took in the last run, ROWTIMES va<TAB>seconds; unknown = DEF s) are dealt to the hosts in proportion to their threads (LPT, longest first) and
each host runs its share as ONE orabatch (its workers never wait for each other); the light rest (STATIC=0.8 of the estimated time is static) goes in small chunks that any host
takes when it is done (balances a40's load and the estimate's error). Writes q/c_0000.. (static, one per host: file own_HOST names it, pre-marked .taken) and q/c_0100.. (dynamic)."""
import sys, os
O, RT, HOSTS = sys.argv[1], sys.argv[2], sys.argv[3]
DEF = float(os.environ.get('ROWDEF', '2')); SFRAC = float(os.environ.get('STATIC', '0.8')); CH = int(os.environ.get('CH', '0'))
hs = [(h.split(':')[0], max(1, int(h.split(':')[1]))) for h in HOSTS.split(',') if h]
tm = {}
if os.path.exists(RT):
    for l in open(RT):
        p = l.split()
        if len(p) >= 2:
            try: tm[p[0]] = float(p[1])
            except ValueError: pass
rows = [l.split()[0] for l in open(O + '/all.lst') if l.strip()]
rows = list(dict.fromkeys(rows)); unk = [v for v in rows if v not in tm]; rows = sorted((v for v in rows if v in tm), key=lambda v: -tm[v])   # rows never timed: dynamic chunks only (a static share of unknown rows once left pctest alone with 330 rows for 13 min)
tot = sum(tm[v] for v in rows); load = {h: 0.0 for h, _ in hs}; share = {h: [] for h, _ in hs}; cum = 0.0; i = 0
w = dict(hs)
while i < len(rows) and cum < SFRAC * tot:
    v = rows[i]; t = tm[v]; h = min(load, key=lambda x: (load[x] + t) / w[x]); load[h] += t; share[h].append(v); cum += t; i += 1
rest = rows[i:] + unk; os.makedirs(O + '/q', exist_ok=True)
for k, (h, _) in enumerate(hs):
    if not share[h]: continue
    n = 'c_%04d' % k; open(O + '/q/' + n, 'w').write('\n'.join(share[h]) + '\n'); os.mkdir(O + '/q/' + n + '.taken'); open(O + '/own_' + h, 'w').write(n)
ch = CH or max(30, min(120, -(-len(rest) // (len(hs) * 4)) if rest else 30))
for j in range(0, len(rest), ch): open(O + '/q/c_%04d' % (100 + j // ch), 'w').write('\n'.join(rest[j:j + ch]) + '\n')
print('plan: %d rows (%d never timed), est %.0f thread-s; static %d rows (%s), dynamic %d rows in %d chunks of %d' % (len(rows) + len(unk), len(unk), tot, i, ' '.join('%s %d' % (h, len(share[h])) for h, _ in hs), len(rest), -(-len(rest) // ch) if rest else 0, ch))
